# Day 96: Command Line Argument Parser

## Learning Objectives
- Understand command line argument conventions
- Learn to parse positional and optional arguments
- Implement flag and value parsing
- Practice building developer-friendly APIs
- Handle argument validation and help generation

## Concepts Covered
- argc/argv processing
- Short (-f) and long (--flag) option formats
- Positional vs optional arguments
- Boolean flags vs value options
- Required vs optional arguments
- Default values
- Help text generation
- Subcommands

## Tasks

### Task 1: Basic Argument Parser
Create a simple argument parser:
- Parse positional arguments
- Parse flags (-v, --verbose)
- Parse key-value options (-n NAME, --name=VALUE)
- Handle unknown arguments

### Task 2: Argument Definition API
Design a fluent API for defining arguments:
- Add positional arguments
- Add optional arguments with short/long names
- Specify types (string, int, bool)
- Set default values
- Mark as required

### Task 3: Validation and Errors
Implement argument validation:
- Check required arguments are present
- Validate argument types
- Provide helpful error messages
- Suggest similar arguments for typos

### Task 4: Help Generation
Auto-generate help text:
- Usage line
- Description
- Argument list with descriptions
- Examples section

## Bonus Challenges
1. Add subcommand support (git-style)
2. Support configuration file fallback
3. Implement bash completion generation
4. Add environment variable fallback

## Common Mistakes to Avoid
- Not handling edge cases (empty args, equals in value)
- Poor error messages for users
- Not supporting both -f value and --flag=value formats
- Forgetting to handle -- (end of options)
- Case sensitivity issues

## Expected Output
```
$ myapp --help
Usage: myapp [OPTIONS] <input> [output]

A sample application demonstrating argument parsing.

Arguments:
  <input>             Input file path (required)
  [output]            Output file path (default: stdout)

Options:
  -v, --verbose       Enable verbose output
  -n, --name NAME     Specify name
  -c, --count NUM     Number of iterations (default: 1)
  -h, --help          Show this help message

$ myapp -v --name=test input.txt
Verbose: true
Name: test
Input: input.txt
```
