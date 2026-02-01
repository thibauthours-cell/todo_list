/*
 * 42 PROJECT, 2026
 * todo list - main file
 * file description :
 * 	- Use a loop to ask user input
 * 	- parse the input and can detect the command and the parameter
 * 	- execute the command
 *
*/

#include "../include/todo.h"

int main(void)
{
	char input[250];
	char *command;
	char *parameter;
	t_task *task_list = NULL;

	printf("________________\n");
	printf("|		|\n");
	printf("|   Todo List   |\n");
	printf("|  Version 1.0  |\n");
	printf("|_______________|\n\n");

	printf("Type 'help' to see all the commands\n");
	printf("Type 'exit' to exit the todo list\n");


	while (1)
	{
		printf("> ");
		if (fgets(input, sizeof(input), stdin) == NULL)
			break;

		//Delete \n
		input[strcspn(input, "\n")] = 0;

		//Check quit
		if (strcmp(input, "quit") == 0 || strcmp(input, "exit") == 0)
		{
			printf("Goodbye !\n");
			break;
		}

		//Check empty expression
		if (strlen(input) == 0)
			continue;

		//Process the command
		command = ft_get_user_command(input);
		parameter = ft_get_user_parameter(input);

		if (strcmp(command, "add") == 0 && parameter)
			task_list = ft_command_add(task_list, parameter);
		else if (strcmp(command, "list") == 0)
			ft_command_list(task_list, parameter);
		else if (strcmp(command, "done") == 0 && parameter)
			ft_command_done(task_list, parameter);
		else if (strcmp(command, "delete") == 0 && parameter)
			ft_command_delete(&task_list, parameter);
		else if (strcmp(command, "help") == 0)
			ft_command_help();
		else if (strcmp(command, "save") == 0 && parameter)
			ft_command_save(task_list, parameter);
		else if (strcmp(command, "load") == 0 && parameter)
			task_list = ft_command_load(task_list, parameter);
		else
			printf("Please enter a valide command, you can type 'help' to see the commands\n");

		free(command);
		free(parameter);
	
	}

	ft_free_task_list(task_list);

	return (0);
}
