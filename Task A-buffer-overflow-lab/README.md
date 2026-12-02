# Task A – Vulnerability Discovery and Remediation

This project implements a small C "User Access Control System" that accepts a
username and stores it in a fixed-size stack buffer. It demonstrates a
**stack-based buffer overflow** that lets unchecked input corrupt an
adjacent local variable (`accessLevel`) and bypass the application's
access-control check, then remediates the flaw using secure input handling.

## Project structure

```
.
├── vulnerable/
│   ├── vulnerable.c     – deliberately flawed version
│   └── vulnerable       – compiled binary
├── secure/
│   ├── secure.c         – remediated version
│   └── secure           – compiled binary
├── evidence/
│   ├── 01_compile_and_normal_run.png
│   ├── 02_exploit_run.png
│   ├── 03_secure_normal_run.png
│   └── 04_secure_exploit_attempt.png
└── README.md            – this report
```

---

## 1. Environment and build

Built and tested on Ubuntu Linux (gcc), using the lab's standard
"protections-off" compile flags so the overflow is deterministic and easy
to observe, exactly as specified in the lab brief:

```bash
sudo apt update
sudo apt install build-essential gdb valgrind

gcc -g -fno-stack-protector -z execstack -o vulnerable vulnerable.c
gcc -g -fno-stack-protector -z execstack -o secure     secure.c
```

- `-fno-stack-protector` disables the compiler's stack-canary defence so the
  overwrite isn't caught and aborted before it can be observed.
- `-z execstack` matches the lab's own compile line.
- `-g` keeps debug symbols for inspection.

---

## 2. The vulnerability (`vulnerable/vulnerable.c`)

```c
#include <stdio.h>

int main(void)
{
    char username[8];
    int accessLevel = 0;

    printf("===== User Access Control System =====\n");
    printf("Enter username: ");

    /* Deliberately vulnerable input handling for local coursework. */
    if (scanf("%s", username) != 1)
    {
        printf("Error: Unable to read username.\n");
        return 1;
    }

    printf("\nUsername: %s\n", username);
    printf("Access Level: %d\n", accessLevel);

    if (accessLevel == 1)
    {
        printf("Administrator access granted.\n");
    }
    else
    {
        printf("Administrator access denied.\n");
    }

    return 0;
}
```

### Root cause

`scanf("%s", username)` has **no field-width limit**, so it keeps writing
bytes into `username` for as long as the input stream provides
non-whitespace characters, regardless of the fact that `username` is only
8 bytes long. Any input longer than 7 characters (the 8th byte is reserved
for the terminating `'\0'`) overruns the buffer and writes into whatever
memory sits immediately after it on the stack — in this case, `accessLevel`.
Because `accessLevel` gates the privileged branch
(`if (accessLevel == 1)`), controlling those bytes is equivalent to
controlling authorisation, with no credential ever checked.

This is a textbook instance of **CWE-121 (Stack-based Buffer Overflow)**
leading to **CWE-284 (Improper Access Control)**.

### Baseline (normal) behaviour

Compiling and running with a short, legitimate username confirms the
program behaves correctly before any attack is attempted:

```
===== User Access Control System =====
Enter username: alice

Username: alice
Access Level: 0
Administrator access denied.
```

*(See `evidence/01_compile_and_normal_run.png`.)*

---

## 3. Exploitation method

### 3.1 Craft the payload

`username[8]` holds 8 bytes. Supplying exactly 8 filler bytes fills it
completely with no room left for a null terminator, so the next bytes sent
overflow directly into the adjacent variable, `accessLevel`:

```
[8 bytes of filler to fill username] + [4 bytes: desired accessLevel value, little-endian]
```

Following the same method the lab brief itself uses for the `x`/`y`
example (feeding raw bytes via the shell, rather than typing escape
sequences literally), the payload is generated using the **bash `printf`
builtin**, which interprets `\xHH` sequences as real bytes:

```bash
printf 'AAAAAAAA\x01\x00\x00\x00' | ./vulnerable
```

- `AAAAAAAA` → 8 bytes, fills `username[8]` completely.
- `\x01\x00\x00\x00` → the 4 raw bytes representing the integer `1` in
  memory (little-endian), which spill past the buffer and land exactly on
  `accessLevel`, setting it to `1`.

### 3.2 Result

```
===== User Access Control System =====
Enter username: 
Username: AAAAAAAA
Access Level: 1
Administrator access granted.
```

*(See `evidence/02_exploit_run.png`.)*

The first 8 bytes of the payload fill `username` completely; the final 4
bytes spill past it and overwrite `accessLevel`, flipping the
authorisation check — without ever supplying a password, admin username,
or any privileged credential.

### 3.3 Why this is dangerous beyond this toy example

This program only demonstrates corrupting an adjacent `int`, but the same
root cause (an unbounded `scanf("%s", ...)`/`gets()` call) is what allows
real-world stack buffer overflows to overwrite saved registers or the
return address, leading to arbitrary code execution rather than just a
flipped flag. The remediation below removes the unbounded write entirely,
closing off both this toy exploit and the broader class of attack.

---

## 4. Remediation (`secure/secure.c`)

```c
#include <stdio.h>
#include <string.h>

#define USERNAME_BUF_SIZE 8   /* usable payload is USERNAME_BUF_SIZE - 1 chars + NUL */

static int read_line(char *dest, size_t capacity)
{
    if (fgets(dest, (int)capacity, stdin) == NULL)
    {
        return 0;
    }

    size_t len = strlen(dest);

    if (len > 0 && dest[len - 1] == '\n')
    {
        dest[len - 1] = '\0';
    }
    else
    {
        /* Input was longer than the buffer: drain the rest of the line
         * so leftover characters don't corrupt the next read. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
        {
            /* discard */
        }
    }

    return 1;
}

int main(void)
{
    char username[USERNAME_BUF_SIZE];
    int accessLevel = 0;

    printf("===== User Access Control System =====\n");
    printf("Enter username: ");

    if (!read_line(username, sizeof(username)))
    {
        printf("Error: Unable to read username.\n");
        return 1;
    }

    printf("\nUsername: %s\n", username);
    printf("Access Level: %d\n", accessLevel);

    if (accessLevel == 1)
    {
        printf("Administrator access granted.\n");
    }
    else
    {
        printf("Administrator access denied.\n");
    }

    return 0;
}
```

### Secure coding practices applied

1. **Bounded read (`fgets`, not `scanf("%s", ...)`).** `fgets` takes an
   explicit capacity (`sizeof(username)`) and never writes past it, so the
   8-byte buffer can no longer be overrun regardless of input length.
2. **Buffer size taken from `sizeof()`**, not a separate hard-coded number,
   so the limit passed to `fgets` can never drift out of sync with the
   actual declared buffer size.
3. **Newline handling done explicitly and safely.** The trailing `\n` kept
   by `fgets` is stripped with a bounds-checked index (`len - 1`, only when
   `len > 0`), rather than blindly indexing.
4. **Leftover input is drained.** If the user's line was longer than the
   buffer, the excess characters still sit in `stdin`. The `else` branch
   reads and discards them up to the next `\n`/`EOF`, so they cannot
   silently feed into (and desynchronise) a later read.

### Baseline (normal) behaviour, secure version

```
===== User Access Control System =====
Enter username: Alice

Username: Alice
Access Level: 0
Administrator access denied.
```

*(See `evidence/03_secure_normal_run.png`.)*

### Re-running the identical exploit against the secure version

```bash
printf 'AAAAAAAA\x01\x00\x00\x00' | ./secure
```

```
===== User Access Control System =====
Enter username: 
Username: AAAAAAA
Access Level: 0
Administrator access denied.
```

*(See `evidence/04_secure_exploit_attempt.png`.)*

### Why the exploit fails here

Note the username printed is `AAAAAAA` — **seven** A's, not eight.
`fgets(username, sizeof(username), stdin)` reserves 1 of the 8 bytes in the
buffer for the mandatory null terminator, so it only ever accepts 7 real
characters. It is physically incapable of writing the 8th `A`, let alone
the following 4 bytes intended to corrupt `accessLevel`. Those leftover
bytes are safely drained from the input stream rather than written into
memory, so `accessLevel` remains `0` and access is correctly denied —
even though the attacker sent the exact same payload that compromised the
vulnerable version.

| Build | Payload sent | `accessLevel` after | Outcome |
|---|---|---|---|
| `vulnerable` | `AAAAAAAA` + `\x01\x00\x00\x00` | `1` | **Administrator access granted** (exploit succeeds) |
| `secure` | `AAAAAAAA` + `\x01\x00\x00\x00` | `0` | Administrator access denied (exploit fails) |

### Further hardening (good practice, beyond the scope of this specific fix)

- Keep the stack protector **enabled** in production builds (omit
  `-fno-stack-protector`) as defence-in-depth.
- Consider `-D_FORTIFY_SOURCE=2 -O2` for extra runtime checks on
  buffer-handling library calls.
- In a real authentication system, `accessLevel` should only ever be set
  after an actual credential check against a trusted store — never derived
  from unvalidated client input.

---

## 5. Conclusion

The vulnerable program's use of an unbounded `scanf("%s", ...)` call allowed
a crafted input to overflow an 8-byte stack buffer and overwrite an
adjacent access-control variable, bypassing authentication entirely. Simply
replacing the unsafe input function with a bounds-checked equivalent
(`fgets`, with explicit capacity and safe leftover-input handling) removed
the overflow condition completely, as verified by re-running the identical
attack against both versions.