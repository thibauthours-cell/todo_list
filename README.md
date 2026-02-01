# TODO-App - advanced todo app with saving feature

## Description
A command-line todo list where you can add and visualize your tasks

- Status pending or is done
- Possibility to save and load a task list file
- use commands and parameters

## Installation
'''bash
make

## Usage
./todo_maker
Then enter the command and a parameter if required with < >:
> add <description> : add a task to your list, description needed
> list : print all your tasks, add parameters <pending> or <done> to see only the pending tasks or finished tasks
> done <ID> : Mark a task as done, put the task number in parameter
> delete <ID> : Delete a task, put the task number in parameter
> help : print all the available commands
> save <filename> : save your tasks in a file you can load later, put your file name in parameter
> load <filename> : load all the tasks from a file you saved before, put the file name in parameter

## Architecture
Files
    > src/main.c - Main loop and user interface
    > src/task_list.c - all related to the list manipulation
    > src/io.c - save and load a file
    > src/commands.c - command and parameter treatment
    > src/utils.c - Helper functions
    > include/todo.h - header declarations
    > tlist_files/ - folder for saved lists

## Testing
> make run          # Run the todo app
> make valgrind     # Check for memory leaks
> make clean        # clean object files
> make fclean       # Clean everythimg

## Author
Thibaut - Ecole 42 Piscime preparation
