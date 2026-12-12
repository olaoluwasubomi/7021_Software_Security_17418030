# Task E – Compliance and Supply Chain

## Task Overview

The objective of this task is to generate a Software Bill of Materials (SBOM) for a containerised application and explain how it supports compliance with the NIST Secure Software Development Framework (SSDF).

An SBOM provides an inventory of software components and dependencies, improving software supply chain transparency and supporting vulnerability management.

## Implementation

The Python Flask e-commerce application was containerised using Docker. Anchore Syft was used to analyse the container image and generate an SBOM in CycloneDX JSON format.

Following successful local SBOM generation, GitHub Actions was used to automate the process through the `generate-sbom.yml` workflow.

The workflow performs the following operations:

- Automatically executes when changes are pushed to the main or master branch.
- Retrieves the application source code from the repository.
- Builds the Docker image from the `webapp` directory.
- Generates an SBOM using Anchore Syft.
- Uploads the generated `sbom.json` file as a downloadable artifact named `cyclonedx-sbom`.

## NIST SSDF Compliance Mapping

### PS.1 – Protect Software

GitHub Actions builds the container within a temporary Ubuntu environment using version-controlled source code. This reduces manual intervention and opportunities for unauthorised modifications during the build process.

### PW.4 – Produce Well-Secured Software

The generated SBOM identifies third-party software components, their installed versions and available licence information. This improves dependency traceability and supports the secure reuse and management of software components.

### RV.1 – Respond to Vulnerabilities

The machine-readable CycloneDX JSON format enables integration with automated vulnerability scanning tools. This supports ongoing vulnerability identification by allowing software components to be compared against known vulnerability databases.

## Results

The automated GitHub Actions workflow successfully generated a CycloneDX SBOM containing 2,858 component entries, including software libraries, applications, operating system components and files.

The generated SBOM identified dependencies such as Flask 3.0.3, including its BSD-3-Clause licence.

The implementation improved software supply chain transparency, automated dependency inventory generation and established a foundation for continuous vulnerability monitoring while supporting the relevant NIST SSDF practices.
