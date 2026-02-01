/*
 * 42 PROJECT, 2026
 * io file
 * file description :
 *
 * ft_save_file :
 * 	- try to open the file or create it if not found
 * 	- write the tasks in format : "ID;description;status", or rewrite everything if a file was already existing
 * 
 * ft_load_file :	
 * 	- try to open the file and return if not found
 * 	- scan line by line, extracting the information and create a task with it with ft_add_task
 * 	- return a pointer to the head of the task list created
 */

#include "../include/todo.h"

//Saving a file
void ft_save_file(char *file_name, t_task *task_list)
{
	t_task *current;
	FILE *file = fopen(file_name, "w");
	if (!file)
	{
		perror("fopen");
		return;
	}
	if (task_list == NULL) return;

	fputs("ID;description;status\n", file);
	current = task_list;
	while (current != NULL)
	{
		fprintf(file, "%d;%s;%d\n", current->id, current->description, current->is_done);
		current = current->next;
	}

	if (fclose(file) == EOF) 
	{
		perror("fclose");
		return;
	}

	printf("Task list saved succsesfully in %s\n", file_name);
}

//Load a file
t_task *ft_load_file(char *file_name)
{
	t_task	*head = NULL;
	char	line[255];
	int	id;
	char	description[250];
	int	is_done;

	if (file_name == NULL) return NULL;
	FILE *file = fopen(file_name, "r");
	if (!file)
	{
		perror("fopen");
		return (NULL);
	}

	//Data harvesting
	fgets(line, sizeof(line), file); //skip 1st line
	while (fgets(line, sizeof(line), file))
	{
		if (sscanf(line, "%d;%249[^;];%d", &id, description, &is_done) == 3)
		{
			head = ft_add_task(head, description, id, is_done);
		}
	}
	
	printf("Succesfully loaded %s\n", file_name);
	return (head);


	return (NULL);
}
