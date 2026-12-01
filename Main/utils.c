#include "gamble.h"

float calculate_multiplier(float prob)
{
    float multi = 1 / prob * 1;
    return (multi);
}

void print_chars(int num, char c)
{
    int i = 0;
    while (i < num)
    {
        printf("%c", c);
        i++;
    }
}

void play_sound(char *file_path)
{
    int pid = fork();
    int dev_null;
    char *args[] = {"aplay", file_path, NULL};


    if (pid == 0) {
        
        dev_null = open("/dev/null", O_WRONLY);
        if (dev_null == -1)
        {
            perror("open");
            exit(EXIT_FAILURE);
        }
        if (dup2(dev_null, STDOUT_FILENO) == -1 || dup2(dev_null, STDERR_FILENO) == -1)
        {
            perror("dup2");
            close(dev_null);
            exit(EXIT_FAILURE);
        }
        close(dev_null);
        if (execvp("aplay", args) == -1)
        {
            perror("execvp");
            exit(EXIT_FAILURE);
        }
        perror("execvp");
        exit(EXIT_FAILURE);
    }
    else if (pid < 0)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
}

void	free_fonts(char **fonts)
{
	int	i;

	i = 0;
	while (fonts[i])
	{
		free(fonts[i]);
		i++;
	}
	free(fonts);
}