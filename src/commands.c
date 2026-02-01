/*
 * 42 PROJECT, 2026
 * todo list - commands file
 * file description :
 * ft_get_user_command: 
 * 	- parse the input to isolate the command
 * 	- ignores spaces at the start, put everything to lower case to avoid break issues
 * 	- return the pointer of the command
 *
 * ft_get_user_parameter :
 * 	- parse the input to isolate the parameter
 * 	- return directly if char '<' is not found
 * 	- else copy the parameter between "< >", ignoring spaces, everything to lower case
 * 	- return a pointer to the parameter
 *
 * ft_command_add :
 * 	- check the parameter and call the ft_add_task function
 *
 * ft_command_list :
 * 	- analyze the parameter and transform it into a char ('A', 'P', 'D')
 * 	- call the ft_print_list function with the new parameter
 *
 * ft_command_done :
 * 	- check if the parameter is valid then execute the function ft_task_completed
 *
 * ft_command_delete :
 * 	- check if the parameter is valid then execute the function ft_delete_task
 *
 * ft_command_help :
 * 	- print all the available commands with a description
 *
 * ft_command_save :
 * 	- check if the task list is not empty
 * 	- adapt the file name (add directory, add .txt if needed)
 * 	- execute the function ft_save_file
 *
 * ft_command_load :
 * 	- free the active task list
 * 	- adapt the file name (add directory, add .txt if needed)
 * 	- execute the function ft_load_file
 */

#include "../include/todo.h"


//Parsing the user input to isolate the command
char *ft_get_user_command(char *input)
{
	char *command;
	int count;
	int i;
	int j;

	if (input == NULL) return (NULL);

	//Memory allocation for command
	count = 0;
	while (input[count] != '\0')
		count++;
	command = malloc(sizeof(char) * (count + 1));
	if (command == NULL)
	{
		printf("Error: Malloc failed in ft_get_user_command\n");
		return (NULL);
	}

	//Ignoring spaces at the start of the expression
	i = 0;
	while (input[i] == ' ')
		i++;

	//Copying the command only
	//Puting every char to lower to avoid syntax break issues
	j = 0;
	while (input[i] != '\0' && input[i] != '<')
	{
		if(input[i] == ' ')
		{
			i++;
			continue;
		}
		command[j] = input[i];
		if(isupper((unsigned char)command[j]))
			command[j] = tolower(((unsigned char)command[j]));
		i++;
		j++;
	}
	command[j] = '\0';

	return (command);
}

//Parsing the user input to isolate the parameter
char *ft_get_user_parameter(char *input)
{
	char *parameter;
	int count;
	int i;
	int j;

	if (input == NULL)
	{
		return (NULL);	
	}

	//Memory allocation for parameter (and returning NULL if no parameter detected)
	i = 0;
	count = 0;
	while (input[i] != '<' && input[i] != '\0') i++;
	while (input[i] != '>' && input[i] != '\0')
	{
		count++;
		i++;
	}
	if (input[i] == '\0') return (NULL);
	parameter = malloc(sizeof(char) * (count + 1));
	if (parameter == NULL)
	{
		printf("Error: malloc failed on ft_get_user_parameter\n");
		return (NULL);
	}
	
	//Copying the parameter only
	i = 0;
	while (input[i] != '<' && input[i] != '\0') i++;
	i++;
	while (input[i] == ' ') i++;
	j = 0;
	while (input[i] != '>' && input[i] != '\0')
	{
		parameter[j] = input[i];
		i++;
		j++;
	}
	parameter[j] = '\0';

	if (strlen(parameter) == 0) return (NULL);

	return(parameter);
}

//The ADD command
t_task *ft_command_add(t_task *head, char *description)
{
	if (description == NULL)
	{
		printf("Error: No parameter\n");
		return (NULL);
	}
	head = ft_add_task(head, description, 0, 0);
	return (head);
}

//The LIST command
void ft_command_list(t_task *head, char *parameter)
{
	if (head == NULL)
	{
		printf("Task list is empty\n");
		return;
	}
	if (parameter == NULL || strcmp(parameter, "all") == 0)
		ft_print_tasks(head, 'A');
	else if (strcmp(parameter, "done") == 0)
		ft_print_tasks(head, 'D');
	else if (strcmp(parameter, "pending") == 0)
		ft_print_tasks(head, 'P');
	else
		printf("Error: parameter not recognized\n");
	
}

//The DONE command
void ft_command_done(t_task *head, char *parameter)
{
	int id;
	if (head == NULL)
	{
		printf("Task list is empty\n");
		return;
	}
	if (ft_is_number(parameter))
	{
		id = atoi(parameter);
		ft_task_completed(head, id);
	}
	else
		printf("You must enter a valid ID\n");
}

//The DELETE command
void ft_command_delete(t_task **head, char *parameter)
{
	int id;
	if (head == NULL)
	{
		printf("Task list is empty\n");
		return;
	}
	if (ft_is_number(parameter))
	{
		id = atoi(parameter);
		ft_delete_task(head, id);
	}
	else
		printf("You muste enter a valid ID\n");
}

//The HELP command
void ft_command_help(void)
{
	printf("COMMANDS LIST :\n\n");

	printf("- add <description...>\n");
	printf("	-> Add a nex task to the task list\n");
	printf("	-> Write your task description between < >\n\n");

	printf("- list\n");
	printf("	-> Print all your tasks, u can use parameters with < >\n");
	printf("	-> list <pending> : See all the pending tasks\n");
	printf("	-> list <done> : See all the completed tasks\n\n");

	printf("- done <id>\n");
	printf("	-> Mark a task at a certain ID as done\n\n");

	printf("- delete <id>\n");
	printf("	-> Delete a task at a certain ID\n\n");
}

//The SAVE command
void ft_command_save(t_task *head, char *parameter)
{
	char *file;
	if (parameter == NULL) return;
	if (head == NULL)
	{
		printf("Task list is empty\n");
		return;
	}
	file = ft_check_folder_name(parameter);
	ft_save_file(file, head);
	free(file);
}

//The LOAD command
t_task *ft_command_load(t_task *task_list, char *parameter)
{
	char *file;
	if (parameter == NULL) return NULL;
	if (task_list != NULL)
		ft_free_task_list(task_list);
	file = ft_check_folder_name(parameter);
	task_list = ft_load_file(file);
	free(file);
	return (task_list);
}
