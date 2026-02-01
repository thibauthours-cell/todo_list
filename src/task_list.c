/*
 * 42 PROJECT, 2026
 * todo list - task list file
 * file description :
 *
 * ft_add_task : Add a new task at the end of the task list, or initialize it with the 
 * new task if the list is still empty
 *
 * ft_print_tasks : Print each element of the task list, take 'A', 'P' or 'D' as a parameter
 * 	- 'A' : Print the whole list
 * 	- 'P' : Print only the pending tasks of the list
 * 	- 'D' : Print only the done tasks of the ilst
 *
 * ft_free_task_list : Free the whole task list
 *
 * ft_task_completed : Mark the task at the id given as completed
 *
 * ft_delete_task : Delete a task at a given id and update the id of the other tasks if needed
*/ 

#include "../include/todo.h"

//Adding a task
t_task *ft_add_task(t_task *head, char *description, int id, int is_done)
{
	t_task *new_task;
	t_task *current;

	new_task = (t_task *)malloc(sizeof(t_task));
	if (new_task == NULL)
	{
		printf("Error: malloc failed on ft_add_task");
		return (NULL);
	}

	//Copying the description
	new_task->description = malloc(strlen(description) + 1);
	if (new_task->description == NULL)
	{
		printf("Error: malloc failed on new_task->description on ft_add_task\n");
		return (NULL);
	}
	strcpy(new_task->description, description);

	if (id == 0)
		new_task->id = 1;
	else
		new_task->id = id;
	new_task->is_done = is_done;
	new_task->next = NULL;
	new_task->prev = NULL;

	if (head == NULL)
	{
		head = new_task;
		return (head);
	}

	current = head;
	while (current->next != NULL)
	{
		current = current->next;
	}
	current->next = new_task;
	if (id == 0)
		new_task->id = current->id + 1;
	else
		new_task->id = id;
	new_task->prev = current;

	return (head);
}

//Print task list
//par = 'A' -> All, par = 'P' -> Pending, par = 'D' -> Done
void ft_print_tasks(t_task *head, char par)
{
	t_task *current;
	char status;

	if (head == NULL) return;

	printf("TASK LIST:\n");
	current = head;
	while(current != NULL)
	{
		if (current->is_done == 0) status = ' '; else status = 'X';
		if (par == 'A' ||
			(par == 'P' && current->is_done == 0) ||
			(par == 'D' && current->is_done == 1))
		{
			printf("[%c] %d: [%s]\n", status, current->id, current->description);
		}
		current = current->next;
	}
}

//Free task list
void ft_free_task_list(t_task *head)
{
	t_task *current;
	t_task *next;
	if(head == NULL) return;
	current = head;
	while (current != NULL)
	{
		next = current->next;
		free(current->description);
		free(current);
		current = next;
	}
}

//Mark a task as completed
void ft_task_completed(t_task *head, int id)
{
	t_task *current;
	if (head == NULL) return;
	current = head;
	while (current != NULL)
	{
		if (current->id == id)
		{
			current->is_done = 1;
			return;
		}
		current = current->next;
	}
	printf("Error: Impossible to find a task at this id\n");
}

//Delete a task
void ft_delete_task(t_task **head, int id)
{
	t_task *current;
	t_task *prev;
	t_task *task_to_delete;
	current = *head;
	while (current != NULL)
	{
		if (current->id == id)
		{
			task_to_delete = current;
			if (current->prev == NULL)
			{
				(current->next)->prev = NULL;
				*head = current->next;
			}
			else
			{
				prev->next = current->next;
				if(current->next != NULL)
					(current->next)->prev = current->prev;
			}
			while(current != NULL)
			{
				current->id -= 1;
				current = current->next;
			}
			free(task_to_delete->description);
			free(task_to_delete);
			return;
		}
		prev = current;
		current = current->next;
	}
	printf("Error: Impossible to find a task at this id\n");
}
