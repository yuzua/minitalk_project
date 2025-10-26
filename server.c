#include "http.h"

void	service(FILE *in, FILE *out, char *docroot)
{
	struct HTTPRequest *rep;

	rep = read_request(in);
	respond_to(rep, out, docroot);
	free_request(rep);
}

void	respond_to(struct HTTPRequest *rep, FILE *out, char *docroot)
{
	if (strcasecmp(rep->method, "GET") == 0)
		do_file_response(rep, out, docroot);
	else if (strcasecmp(rep->method, "HEAD") == 0)
		do_file_response(rep, out, docroot);
	else if (strcasecmp(rep->method, "POST") == 0)
		method_not_allowed(rep, out);
	else
		not_implemented(rep, out);
}

struct FileInfo *get_file_info(char *path, char *docroot)
{
	struct FileInfo *info;
	struct stat st;

	info = xmalloc(sizeof(struct FileInfo));
	info->path = build_fspath(docroot, path);
	if (stat(info->path, &st) == 0 && S_ISREG(st.st_mode))
	{
		info->size = (long)st.st_size;
		info->ok = 1;
	}
	else
	{
		info->size = 0;
		info->ok = 0;
	}
	return info;
}

char	*build_fspath(char *docroot, char *urlpath)
{
	char *path;

	path = xmalloc(strlen(docroot) + strlen(urlpath) + 1);
	sprintf(path, "%s%s", docroot, urlpath);
	return path;
}

void	free_file_info(struct FileInfo *info)
{
	if (!info) return;
	free(info->path);
	free(info);
}

const char *guess_content_type(struct FileInfo *info)
{
	const char *p = strrchr(info->path, '.');
	if (!p) return "application/octet-stream";
	++p;
	if (strcasecmp(p, "html") == 0 || strcasecmp(p, "htm") == 0) return "text/html";
	if (strcasecmp(p, "txt") == 0) return "text/plain";
	if (strcasecmp(p, "css") == 0) return "text/css";
	if (strcasecmp(p, "js") == 0) return "application/javascript";
	if (strcasecmp(p, "json") == 0) return "application/json";
	if (strcasecmp(p, "png") == 0) return "image/png";
	if (strcasecmp(p, "jpg") == 0 || strcasecmp(p, "jpeg") == 0) return "image/jpeg";
	if (strcasecmp(p, "gif") == 0) return "image/gif";
	return "application/octet-stream";
}

void	not_found(struct HTTPRequest *rep, FILE *out)
{
	(void)rep;
	output_common_headers(rep, out, "404 Not Found");
	fprintf(out, "Content-Type: text/plain\r\n\r\n");
	fprintf(out, "Not Found\n");
}

void	method_not_allowed(struct HTTPRequest *rep, FILE *out)
{
	(void)rep;
	output_common_headers(rep, out, "405 Method Not Allowed");
	fprintf(out, "Content-Type: text/plain\r\n\r\n");
	fprintf(out, "Method Not Allowed\n");
}

void	not_implemented(struct HTTPRequest *rep, FILE *out)
{
	(void)rep;
	output_common_headers(rep, out, "501 Not Implemented");
	fprintf(out, "Content-Type: text/plain\r\n\r\n");
	fprintf(out, "Not Implemented\n");
}

void	do_file_response(struct HTTPRequest *rep, FILE *out, char *docroot)
{
	struct FileInfo *info;
	int	fd;
	char buf[BLOCK_BUF_SIZE];
	ssize_t len;

	info = get_file_info(rep->path, docroot);
	if (!info->ok)
	{
		free_file_info(info);
		not_found(rep, out);
		return;
	}
	output_common_headers(rep, out, "200 OK");
	fprintf(out, "Content-Length: %ld\r\n", info->size);
	fprintf(out, "Content-Type: %s\r\n", guess_content_type(info));
	fprintf(out, "\r\n");
	if (strcmp(rep->method, "HEAD") != 0)
	{
		fd = open(info->path, O_RDONLY);
		if (fd < 0)
			log_exit("failed to open file");
		for (;;)
		{
			len = read(fd, buf, BLOCK_BUF_SIZE);
			if (len < 0)
				log_exit("failed to read file");
			else if (len == 0)
				break;
			if (fwrite(buf, 1, (size_t)len, out) < (size_t)len)
				log_exit("failed to write file");
		}
		close(fd);
	}
	fflush(out);
	free_file_info(info);
}

void	output_common_headers(struct HTTPRequest *rep, FILE *out, char *status)
{
	time_t																t;
	struct	tm	*tm;
	char	time_buf[64];

	(void)rep; /* rep is unused for common headers */
	t = time(NULL);
	tm = gmtime(&t);
	if (!tm)
		log_exit("failed to get time");
	strftime(time_buf, sizeof(time_buf), "%a, %d %b %Y %H:%M:%S GMT", tm);
	fprintf(out, "HTTP/1.%d %s\r\n", HTTP_VERSION_MINOR, status);
	fprintf(out, "Date: %s\r\n", time_buf);
	fprintf(out, "Server: %s\r\n", SERVER_NAME);
	fprintf(out, "Connection: close\r\n");
}

