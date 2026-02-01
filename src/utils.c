/*
 * 42 PROJECT, 2026
 * utils file
 * file description :
 *
 * ft_is_number : 
 * 	- Parse the string and check if thw whole str is a number or not
 *
 * ft_check_txt_name : 
 * 	- add the folder name then check if a name ends with .txt, if not, add it
 * 	- file_name -> folder/file_name
 * 	- then if the txt extension is not detected: folder/file_name -> folder/file_name.txt
 */

#include "../include/todo.h"

int ft_is_number(const char *str)
{
	int i; 

	if (str == NULL || strlen(str) == 0)
		return (0);

	i = 0;
	while (str[i] != '\0')
	{
		if (!isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

//Add folder name, then check if the extension is .txt, adding it if needed
char *ft_check_folder_name(char *file_name)
{
	char *new_name;
	int i;
	int j;
	if (file_name == NULL) return (NULL);

	//adding the file directory
	new_name = malloc(sizeof(new_name) * (strlen(file_name) + 18));
	if (new_name == NULL) return NULL;
	strcpy(new_name, "tlist_files/");
	i = 12;
	j = 0;
	while (file_name[j] != '\0')
	{
		new_name[i] = file_name[j];
		i++;
		j++;
	}
	new_name[i] = '\0';
	
	//adding .txt if needed
	if (i > 4 && (new_name[i - 4] == '.' && new_name[i - 3] == 't'
			&& new_name[i - 2] == 'x' && new_name[i - 1] == 't'))
	{
		return (new_name);
	}
	else
	{
		new_name[i] = '.';
		new_name[i + 1] = 't';
		new_name[i + 2] = 'x';
		new_name[i + 3] = 't';
		new_name[i + 4] = '\0';
		return (new_name);
	}
}

