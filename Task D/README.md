# Task D: Dynamic Analysis and Exploit Development

## 1. Task Overview

The objective of this task was to conduct a web application penetration test against a locally hosted, vulnerable application using a security testing tool. The assessment focused on identifying security vulnerabilities, demonstrating their impact and recommending appropriate security measures.

## 2. Application Overview

The application used for this task was **My Shop**, a Python Flask e-commerce application that uses SQLite to store user accounts, products and customer reviews.

The application supports three levels of user access: regular users, sellers and administrators.

## 3. Implementation

A penetration test was conducted using **Burp Suite Community Edition** to evaluate the application's authentication and authorisation mechanisms.

The testing focused on two security vulnerabilities:

- **Authentication Bypass:** Weaknesses in the application's session management and user identity verification.
- **Insecure Direct Object Reference (IDOR):** Insufficient ownership verification when users interact with application resources.

## 4. Implementation Process

The Flask application was hosted locally at `http://127.0.0.1:8080`, while Burp Suite's proxy listener was configured to use port 8081.

Burp Suite's built-in browser and request inspection features were used to examine HTTP communication between the browser and the application.

A low-privileged test account was used to evaluate authentication controls. The account was subsequently granted seller permissions to assess whether the application correctly enforced product ownership restrictions.

The application's behaviour was examined to determine whether its security mechanisms prevented unauthorised access and modification of resources.

## 5. Results

The penetration test identified two significant security vulnerabilities.

| Vulnerability | OWASP Classification | Severity | Result |
| Authentication Bypass | A07:2021 – Identification and Authentication Failures | Critical | Unauthorised administrative access reported. |
| IDOR | A01:2021 – Broken Access Control | High | Unauthorised product modification demonstrated. |

The authentication assessment revealed weaknesses in session validation, while the IDOR assessment demonstrated that a seller could modify a product belonging to the administrator.

The administrator's product price was changed from £15.99 to £16.00 without the test seller having ownership of the product.

## 7. Conclusion

The implementation demonstrated the practical application of dynamic security testing using Burp Suite. The identified vulnerabilities highlight the importance of secure session management, access control and resource ownership verification in protecting web applications.
