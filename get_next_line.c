#include "get_next_line.h"

static char *read_until_newline(int fd, char *temp)
{
    char *buffer;
    int bytes;

    buffer = malloc(BUFFER_SIZE + 1);
    if (!buffer)
        return NULL;

    bytes = 1;
    while (!ft_strchr(temp, '\n') && bytes > 0)
    {
        bytes = read(fd, buffer, BUFFER_SIZE);
        if (bytes < 0)
        {
            free(buffer);
            free(temp);
            return NULL;
        }
        buffer[bytes] = '\0';
        temp = ft_strjoin(temp, buffer);
    }
    free(buffer);
    return temp;
}

static char *extract_line(char *temp)
{
    int i = 0;
    char *line;

    if (!temp || !temp[0])
        return NULL;

    while (temp[i] && temp[i] != '\n')
        i++;

    line = malloc(i + (temp[i] == '\n') + 1);
    if (!line)
        return NULL;

    i = 0;
    while (temp[i] && temp[i] != '\n')
    {
        line[i] = temp[i];
        i++;
    }
    if (temp[i] == '\n')
        line[i++] = '\n';

    line[i] = '\0';
    return line;
}

static char *update_temp(char *temp)
{
    int i = 0;
    int j = 0;
    char *new_temp;

    while (temp[i] && temp[i] != '\n')
        i++;

    if (!temp[i])
    {
        free(temp);
        return NULL;
    }

    i++; // skip '\n'

    new_temp = malloc(ft_strlen(temp) - i + 1);
    if (!new_temp)
        return NULL;

    while (temp[i])
        new_temp[j++] = temp[i++];

    new_temp[j] = '\0';
    free(temp);
    return new_temp;
}

char *get_next_line(int fd)
{
    static char *temp;
    char *line;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return NULL;

    temp = read_until_newline(fd, temp);
    if (!temp)
        return NULL;

    line = extract_line(temp);
    temp = update_temp(temp);

    return line;
}