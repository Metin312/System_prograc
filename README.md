## 11. Automated Testing

The project contains 12 unit test checks and 10 integration test checks, providing a total of 22 automated test checks.

### Unit Testing

- Student constructor and getters.
- Valid student ID.
- Invalid student ID.
- Zero student ID rejection.
- Student ID overflow rejection.
- Valid email.
- Invalid email.
- Malformed email rejection.
- Valid text.
- Invalid text.
- Text length boundary validation.
- Control character rejection.

### Integration Testing

- Database connection.
- Add student.
- List students.
- Update student.
- Duplicate student ID rejection.
- Duplicate email rejection.
- Record integrity after failed transactions.
- Delete student.
- Nonexistent student update rejection.
- Nonexistent student deletion rejection.

Integration tests use an isolated PostgreSQL environment to protect existing application data.

Run all automated tests:

```bash
sudo ./scripts/test.sh
```

### Test Results

| Test Category | Passed | Failed |
|---|---:|---:|
| Unit Tests | 12 | 0 |
| Integration Tests | 10 | 0 |
| Total | 22 | 0 |

All 22 automated test checks passed successfully during local Docker-based testing.
