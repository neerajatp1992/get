#include "get_next_line.h"

size_t ft_strlen(char *s)
{
    size_t i = 0;
    if (!s)
        return 0;
    while (s[i])
        i++;
    return i;
}

char *ft_strchr(char *s, int c)
{
    int i = 0;

    if (!s)
        return NULL;

    while (s[i])
    {
        if (s[i] == (char)c)
            return (&s[i]);
        i++;
    }
    if (c == '\0')
        return (&s[i]);
    return NULL;
}

char *ft_strdup(char *s)
{
    char *dup;
    int i = 0;

    if (!s)
        return NULL;

    dup = malloc(ft_strlen(s) + 1);
    if (!dup)
        return NULL;

    while (s[i])
    {
        dup[i] = s[i];
        i++;
    }
    dup[i] = '\0';
    return dup;
}

char *ft_strjoin(char *s1, char *s2)
{
    char *res;
    int i = 0;
    int j = 0;

    if (!s1 && !s2)
        return NULL;

    res = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
    if (!res)
        return NULL;

    while (s1 && s1[i])
    {
        res[i] = s1[i];
        i++;
    }
    while (s2 && s2[j])
        res[i++] = s2[j++];

    res[i] = '\0';
    free(s1); // important
    return res;
}