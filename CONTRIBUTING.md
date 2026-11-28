# Working agreements

## Workflow
1. `git switch main && git pull`
2. `git switch -c feature/short-task-name`
3. Make small commits that each do one thing
4. `git push -u origin HEAD`, then open a pull request
5. One teammate reviews; merge with a **merge commit** (no squash)

Everyone commits daily from their own GitHub account.

## Code
- `snake_case` variables and functions; `PascalCase` structs; `UPPER_CASE` constants in `config.h`
- Booleans read as questions: `is_powered_up`, `has_won`
- No unexplained numbers
- Every file has a header; every function has an Author and Purpose comment
- Add `Modified by:` for substantial changes to someone else's function
- Fix all compiler warnings

## Commit messages
Short, present tense: `Add random ghost movement`

## Milestones
- Nov 29: base game playable (`v0.1-core`)
- Dec 1: stretch goals only if all base rules pass; tag `v0.2-twist` when the twist works
- Dec 2 evening: code freeze (`v1.0-demo`)
- Dec 3: demo
