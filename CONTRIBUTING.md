# Contributing Guide

## Branch Strategy

| Branch | Role |
|--------|------|
| `main` | Stable, production-ready |
| `develop` | Integration branch |
| `feature/*` | New features |
| `testing/*` | Test campaigns |
| `release/*` | Release preparation |

## Commit Convention
```
feat(scope):     New feature
fix(scope):      Bug fix
test(scope):     Tests
docs(scope):     Documentation
chore:           Config / tooling
refactor(scope): Refactoring
```

## Workflow

1. Branch off `develop`
2. Work on your feature
3. Open a Pull Request → `develop`
4. `develop` → `main` only for releases