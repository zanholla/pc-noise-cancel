# Git Workflow and Commit Guidelines

## Branch Strategy

### Branch Naming Convention

```
main/           # Production-ready code (protected)
develop/        # Integration branch for features
feature/XXX     # Feature branches (delete after merge)
bugfix/XXX      # Bug fix branches (delete after merge)
hotfix/XXX      # Emergency fixes (delete after merge)
docs/XXX        # Documentation changes
```

### Branch Lifecycle

```
main/
  └── develop/
        ├── feature/noise-cancellation/
        ├── feature/delay-estimation/
        ├── bugfix/audio-dropout/
        └── docs/update-readme/
```

## Commit Guidelines

### Commit Message Format

```
<type>: <subject>

<body>

<footer>
```

### Commit Types

| Type | Description | Example |
|------|-------------|---------|
| `feat` | New feature | `feat: implement LMS filter` |
| `fix` | Bug fix | `fix: handle audio buffer underruns` |
| `docs` | Documentation | `docs: add latency measurement guide` |
| `test` | Test changes | `test: add cross-correlation tests` |
| `refactor` | Code refactoring | `refactor: optimize filter processing` |
| `style` | Formatting | `style: fix indentation` |
| `perf` | Performance | `perf: reduce filter latency` |
| `chore` | Maintenance | `chore: update dependencies` |
| `build` | Build system | `build: add CMake configuration` |
| `ci` | CI/CD | `ci: add test workflow` |

### Commit Message Examples

#### Good Commits
```
feat: implement cross-correlation delay estimation

- Add cross_correlate.h and cross_correlate.c
- Support sub-sample interpolation
- Add tests for delay estimation

Fixes: #123
```

```
fix: handle audio device disconnection

- Check for paDeviceUnavailable error
- Gracefully shut down stream
- Display user-friendly error message

Refs: #456
```

```
docs: add delay measurement documentation

- Explain cross-correlation algorithm
- Document practical considerations
- Include testing procedures
```

```
refactor: optimize LMS filter processing

- Use circular buffer for history
- Reduce memory copies
- Improve cache locality

Performance: 15% faster processing
```

### Bad Commits (Avoid)
```
WIP
Fix stuff
Update
Commit 1
```

## Git Workflow

### Feature Development

```bash
# 1. Create feature branch
git checkout develop
git pull origin develop
git checkout -b feature/noise-cancellation

# 2. Make changes
# Edit files...

# 3. Stage and commit
git add src/filter/lms_filter.c
git commit -m "feat: implement LMS filter"

# 4. Continue developing
# ... more changes ...

# 5. Push feature branch
git push origin feature/noise-cancellation

# 6. Create Pull Request/Merge Request
# (Do this on GitHub/GitLab)
```

### Daily Workflow

```bash
# Start day - update from remote
git checkout develop
git pull origin develop

# Create branch for today's task
git checkout -b task/improve-latency

# Make changes
# ...

# Commit frequently (small, focused commits)
git add .
git commit -m "refactor: extract delay calculation"

# Push to remote (backup)
git push origin task/improve-latency

# End of day - sync with remote
git push origin task/improve-latency
```

### Code Review Process

1. **Create Pull Request**
   - Clear title and description
   - Reference issues
   - Add reviewers

2. **Address Feedback**
   - Make requested changes
   - Push new commits
   - Request re-review

3. **Merge**
   - Squash and merge (usually)
   - Delete branch
   - Update issue

## Push Policy

### When to Push

✅ **Push when:**
- Completed logical unit of work
- Before switching contexts
- At end of day
- Before leaving computer
- After bug fixes

❌ **Don't push when:**
- Code is broken (incomplete feature)
- Testing in progress
- Security vulnerabilities exposed
- Large binary files added

### Pre-Push Checklist

```bash
# 1. Check git status
git status

# 2. Review changes
git diff

# 3. Run tests
make test

# 4. Check for TODOs
grep -r TODO .

# 5. Ensure no debug output
grep -r "printf.*DEBUG" .

# 6. Verify build
make clean && make
```

## Issue Tracking

### Issue Reference in Commits

```
Closes: #123
Fixes: #456
Refs: #789
```

### Issue Format

```
# Title (max 50 chars)

# Description
# Explain what and why, not how

# Steps to reproduce (if bug)
1. ...
2. ...
3. ...

# Expected behavior
# ...

# Actual behavior
# ...

# Environment
- OS: Linux/Windows
- Hardware: [details]
- Software: [versions]
```

## Backup and Recovery

### Regular Backups

```bash
# Push to remote (GitHub/GitLab)
git push origin main
git push origin develop

# Create tag for releases
git tag -a v0.1.0 -m "Version 0.1.0"
git push origin v0.1.0

# Backup repository
git bundle create backup.bundle --all
```

### Recovery Procedures

```bash
# Recover lost commit
git reflog
git checkout <commit-hash>

# Reset to last known good state
git reset --hard origin/develop
```

## Best Practices

### 1. Commit Often
- Small, focused commits
- One logical change per commit
- Easy to revert if needed

### 2. Write Good Messages
- imperative mood: "Add feature" not "Added feature"
- present tense: "Fix bug" not "Fixed bug"
- subject under 50 chars
- explain why, not what

### 3. Test Before Push
- Run all tests
- Check for warnings
- Verify build on all platforms

### 4. Keep Branches Focused
- One feature per branch
- Don't mix unrelated changes
- Clean, focused history

### 5. Document Changes
- Update README for major changes
- Document new features
- Add comments for complex code

## Continuous Integration

### CI/CD Pipeline

```yaml
# .github/workflows/ci.yml
name: CI/CD

on: [push, pull_request]

jobs:
  build:
    runs-on: ${{ matrix.os }}
    strategy:
      matrix:
        os: [ubuntu-latest, windows-latest]
    
    steps:
      - uses: actions/checkout@v3
      - name: Install dependencies
        run: |
          sudo apt-get update
          sudo apt-get install -y portaudio19-dev
      - name: Build
        run: |
          cmake -B build
          cmake --build build
      - name: Run tests
        run: ctest -V
```

## References

- [Git Documentation](https://git-scm.com/doc)
- [GitHub Flow](https://guides.github.com/introduction/flow/)
- [Conventional Commits](https://www.conventionalcommits.org/)
- [A Good Git Workflow](https://www.atlassian.com/git/tutorials/comparing-workflows)
