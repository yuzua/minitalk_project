#ifndef HTTP_H
#define HTTP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <ctype.h>
#include <signal.h>

#define HTTP_VERSION_MINOR	1
#define SERVER_NAME		"simple-c-server"
#define BLOCK_BUF_SIZE		4096
#define LINE_BUFF_SIZE		4096
#define MAX_REQUEST_BODY_LENGTH (1024 * 1024)

typedef void (*sighandler_t)(int);

struct HTTPHeader
{
	char	*name;
	char	*value;
	struct HTTPHeader *next;
};

struct HTTPRequest
{
	int		protocol_minor_version;
	char	*method;
	char	*path;
	struct HTTPHeader *headers;
	char	*body;
	long	body_size;
};

struct HTTPResponse
{
	int		code;
	char	*reason;
	char	*body;
};

struct FileInfo
{
	char	*path;
	long	size;
	int		ok;
};

/* server-side */
void	service(FILE *in, FILE *out, char *docroot);
void	respond_to(struct HTTPRequest *rep, FILE *out, char *docroot);
void	do_file_response(struct HTTPRequest *rep, FILE *out, char *docroot);
void	output_common_headers(struct HTTPRequest *rep, FILE *out, char *status);
struct	FileInfo *get_file_info(char *path, char *docroot);
char	*build_fspath(char *docroot, char *urlpath);
void	free_file_info(struct FileInfo *info);
const char *guess_content_type(struct FileInfo *info);
void	not_found(struct HTTPRequest *rep, FILE *out);
void	method_not_allowed(struct HTTPRequest *rep, FILE *out);
void	not_implemented(struct HTTPRequest *rep, FILE *out);

/* client-side */
struct	HTTPRequest *read_request(FILE *in);
void	read_request_line(struct HTTPRequest *rep, FILE *in);
struct	HTTPHeader *read_header(FILE *in);
long	content_length(struct HTTPRequest *rep);
char	*lookup_header_field_value(struct HTTPRequest *rep, char *name);
void	free_request(struct HTTPRequest *rep);

/* utils */
void	install_signal_handlers(void);
void	trap_signal(int signal, sighandler_t handler);
void	signal_exit(int signal);
void	* xmalloc(size_t size);
void	log_exit(const char *message);
void	upcase(char *s);

#endif /* HTTP_H */


