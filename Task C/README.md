# Task C – Automated Security Testing

## Task overview

This task demonstrates automated Static Application Security Testing (SAST) using GitHub Actions and Semgrep. The objective is to check source code for potential security weaknesses whenever changes are submitted to the repository, review the findings and correct genuine security issues.

## Application used

The target is a Python Flask e-commerce web application with an SQLite database. It supports customers, sellers and administrators, including registration, login, product browsing, product management and reviews. The original application contained unsafe database queries, unsafe HTML rendering and insecure application settings.

## Implementation

The workflow configuration is `.github/workflows/semgrep-sast.yml` in the standalone `web-app` repository. It runs on pushes and pull requests targeting `main` or `master`. GitHub Actions checks out the source code, installs Semgrep and executes the OWASP Top Ten ruleset:

```bash
semgrep scan --config p/owasp-top-ten --error
```

The `--error` option causes the security check to fail when findings are reported. The checkout action was pinned to a specific commit to address the mutable action reference finding.

The initial scan identified 50 blocking findings. The findings were reviewed, unsafe database queries were replaced with parameterised queries, HTML rendering was changed to use templates and Flask debug mode was disabled.

## Finding triage

A false positive is a reported issue that is not a genuine vulnerability in its actual context. A temporary targeted suppression was demonstrated during the exercise; the selected SQL injection finding was genuine and was subsequently corrected. No genuine false positive was conclusively established. The illustrative risk-acceptance ticket was not actual approval. Genuine vulnerabilities should be corrected rather than dismissed.

## Results

| Measure | Initial scan (#6) | Final scan (#7) |
| --- | --- | --- |
| Workflow status | Failed | Successful |
| Reported findings | 50 | 0 |
| Rules executed | 176 | 176 |
| Files scanned | 2 | 7 |
| Workflow duration | 22 seconds | 27 seconds |

The final scan reported zero findings under the selected rules.

## Conclusion

The pipeline automatically identified security findings and passed after remediation. This demonstrates the value of integrating static security checks into software development. Further testing is required to assess runtime behaviour, authentication and other weaknesses outside the scan's coverage.
