#include "http.h"

void	*xmalloc(size_t size)
{
	void	*ptr;
	
	ptr = malloc(size);
	if (!ptr)
		log_exit("failed to allocate memory");
	return (ptr);
}

void	upcase(char *s)
{
	// for (; *s; ++s)
	// 	*s = (char)toupper((unsigned char)*s);
	while (*s)
		*s++ = (char)toupper((unsigned char)*s);
}