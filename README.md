# Mini Shell (msh)

A simple Linux shell implemented in C.

## Features

### 1. Custom Prompt
- Default prompt
  ```
  minishell$:
  ```
- Change prompt using:
  ```
  PS1=new_prompt
  ```
- Spaces around `=` are treated as normal commands.

### 2. Execute Commands
- Executes external Linux commands.
- Parent waits for child completion.
- Empty input redisplays prompt.

Example:
```bash
ls
pwd
date
```

### 3. Special Variables

#### Exit Status
```bash
echo $?
```

#### Shell PID
```bash
echo $$
```

#### Shell Executable Path
```bash
echo $SHELL
```

### 4. Built-in Commands

#### pwd
Displays current working directory.

```bash
pwd
```

#### cd
Change directory.

```bash
cd
cd /home/user
```

#### exit
Terminate shell.

```bash
exit
```

#### jobs
Display stopped/running jobs.

```bash
jobs
```

#### fg
Move most recent stopped job to foreground.

```bash
fg
```

#### bg
Move most recent stopped job to background.

```bash
bg
```

### 5. Signal Handling

#### Ctrl + C
- Sends SIGINT to foreground process.
- If no foreground process exists, redisplays prompt.

#### Ctrl + Z
- Stops foreground process.
- Stores process information for job control.

### 6. Pipe Support

Supports multiple pipes.

Examples:

```bash
ls | wc

ls -l /dev | grep tty | wc -l

ps aux | grep bash | wc -l
```

### 7. Job Control

Supports:

```bash
jobs
fg
bg
```

Stopped processes are maintained using a linked list.

## Project Structure

```
.
├── main.c
├── scan_input.c
├── commands.c
├── liked_list.c
├── minishell.h
├── external.txt
├── Makefile
└── README.md
```

## Build

```bash
make
```

## Run

```bash
./msh
```

or

```bash
make run
```

## Clean

```bash
make clean
```

## Technologies Used

- C Programming
- Linux System Calls
- fork()
- execvp()
- waitpid()
- pipe()
- signal()
- Linked List

## Author

Dattamurte