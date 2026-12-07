# Active Noise Cancellation - Contributing Guide

## Welcome!

Thank you for your interest in contributing to this project! All contributions are welcome.

## How to Contribute

### Reporting Bugs

1. Check if the bug already exists in issues
2. Provide detailed reproduction steps
3. Include environment information
4. Attach logs or screenshots if applicable

### Suggesting Features

1. Check if the feature already exists
2. Explain the problem the feature solves
3. Describe the proposed solution
4. Consider alternatives

### Submitting Code

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests if applicable
5. Update documentation
6. Submit a pull request

## Development Setup

See [BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md) for build instructions.

## Code Style

### C Code Style

- Follow existing code style
- Use meaningful variable names
- Add comments for complex logic
- Include error handling

### Commit Messages

```
type: subject

body

footer
```

Types: feat, fix, docs, test, refactor, perf, chore

## Testing

All contributions should include appropriate tests:

```bash
# Run all tests
ctest -V

# Run specific test
ctest -R test_name -V
```

## Documentation

Update documentation for:
- New features
- Changed APIs
- Configuration options
- Examples

## Questions?

Open an issue or reach out to maintainers.

## Thank You!

Your contributions are appreciated!
