# Active Noise Cancellation - Security Policy

## Supported Versions

| Version | Supported          |
|---------|--------------------|
| 0.1.x   | :white_check_mark: |

## Reporting Security Issues

**DO NOT** file a public issue for security vulnerabilities.

Instead, report responsibly:
1. Email the maintainers
2. Or use GitHub's private vulnerability reporting

Include:
- Description of the vulnerability
- Steps to reproduce
- Potential impact
- Any mitigations known

## Security Best Practices

This project follows:
- Secure coding practices
- Regular dependency updates
- Security scanning in CI/CD

## Known Security Considerations

- Audio data is processed in memory (sanitize before storage)
- No external network access required
- Run with minimal privileges

## Security Checklist

- [ ] No hardcoded secrets
- [ ] Input validation
- [ ] Buffer overflow prevention
- [ ] Secure memory handling

## Contact

Security issues: [maintainer email]
