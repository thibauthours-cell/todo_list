/*
 * 42 PRROJECT, 2026
 * todo list - header
 * file description :
 * header for todo list project
*/

#ifndef TODO_H
#define TODO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//Structure tasks
typedef struct s_task
{
	int		id;
	char		*description;
	int		is_done;
	struct s_task	*next;
	struct s_task	*prev;	
} t_task;

//List management functions
t_task 	*ft_add_task(t_task *head, char *description, int id, int is_done);
void 	ft_print_tasks(t_task *head, char par);
void 	ft_free_task_list(t_task *head);
void	ft_task_completed(t_task *head, int id);
void	ft_delete_task(t_task **head, int id);

//Command functions
char	*ft_get_user_command(char *input);
char	*ft_get_user_parameter(char *input);
t_task	*ft_command_add(t_task *head, char *desciption);
void	ft_command_list(t_task *head, char *parameter);
void	ft_command_done(t_task *head, char *parameter);
void	ft_command_delete(t_task **head, char *parameter);
void	ft_command_help(void);
void	ft_command_save(t_task *head, char *parameter);
t_task	*ft_command_load(t_task *task_list, char *parameter);

//io functions
void	ft_save_file(char *file_name, t_task *task_list);
t_task	*ft_load_file(char *file_name);

//Util functions
int	ft_is_number(const char *str);
char	*ft_check_folder_name(char *file_name);

#endif
