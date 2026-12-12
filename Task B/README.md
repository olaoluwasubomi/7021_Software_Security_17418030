# Task B  Threat Modelling and SDLC

## Task Overview

This task focuses on applying the STRIDE threat modelling methodology to identify potential security threats within a web application and define appropriate security requirements throughout the Software Development Lifecycle (SDLC).

The Python Flask e-commerce application, which uses an SQLite database, was selected for this implementation. OWASP Threat Dragon was used to model the application architecture, identify security threats and document appropriate mitigation strategies.

## Implementation

The application source code (`app.py`) was reviewed to understand its functionality, authentication mechanisms, database interactions and administrative operations.

### Data Flow Diagrams

Two Data Flow Diagrams (DFDs) were developed using OWASP Threat Dragon:

- **Level 0 DFD:** Provides a high-level representation of the application and its interactions with external actors, including visitors, customers and administrators.
- **Level 1 DFD:** Provides a detailed representation of the application's internal processes, including user registration, authentication, product browsing, review management and administrative management, alongside their database interactions.

Trust boundaries were included to distinguish external actors from the internal application environment and identify where untrusted data enters the system.

### STRIDE Threat Analysis

The STRIDE methodology was applied to identify potential security threats. Each threat was documented in OWASP Threat Dragon with a description, severity level, mitigation status and proposed mitigation measures.

| STRIDE Category | Identified Threat | Severity | Status |
|---|---|---|---|
| Spoofing | User impersonation through insecure cookies | High | Open |
| Tampering | Unauthorised manipulation of review data | High | Open |
| Repudiation | Lack of accountability for administrative actions | Medium | Open |
| Information Disclosure | Exposure of sensitive user credentials | High | Mitigated |
| Denial of Service | Resource exhaustion through excessive authentication requests | Medium | Open |
| Elevation of Privilege | Unauthorised access to administrative functionality | High | Open |

## Security Requirements

Based on the identified threats, the following security requirements were established:

- Implement secure authenticated sessions.
- Enforce server-side input validation.
- Maintain secure audit logs for administrative activities.
- Use bcrypt password hashing to protect user credentials.
- Implement rate limiting on authentication endpoints.
- Enforce server-side role-based access control.

These requirements support the integration of security into the design, implementation, testing and maintenance stages of the SDLC.

## Implementation Results

The threat modelling exercise identified six security threats covering all six STRIDE categories.

- **Total threats identified:** 6
- **Mitigated threats:** 1
- **Open threats:** 5
- **Open high-severity threats:** 3
- **Open medium-severity threats:** 2

The plaintext password storage threat was recorded as mitigated following the implementation of bcrypt password hashing. The remaining five threats were documented with proposed mitigation strategies for future implementation.

An OWASP Threat Dragon report was generated to consolidate the identified threats, severity classifications and mitigation strategies.

## Conclusion

The implementation demonstrated how threat modelling can be used to identify security risks, prioritise vulnerabilities and establish security requirements throughout the Software Development Lifecycle. It also provided a foundation for subsequent security testing and vulnerability remediation.

## Tools and Technologies

- OWASP Threat Dragon
- STRIDE Threat Modelling Methodology
- Python Flask
- SQLite
