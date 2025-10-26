#include "http.h"

// struct	HTTPResponse
// {
// 	int		code;
// 	char	*reason;
// 	char	*body;
// };

// #define	LINE_BUFF_SIZE	4096


// #include <string.h>

// struct	HTTPHeader
// {
// 	char	*name;
// 	char	*value;
// 	struct	HTTPHeader *next;
// };

// struct	HTTPRequest
// {
// 	int		protocol_minor_version;
// 	char	*method;
// 	char	*path;
// 	struct	HTTPHeader *headers;
// 	char	*body;
// 	long	body_size;
// };

int	main(int argc, char **argv)
{
	if (argc != 2)
	{
        // 引数の数確認
		write(1, "Usage: ./a.out <file>\n", 22);
		return (1);
	}
	// シグナルの補足
	install_signal_handlers();
	// サービスの提供
	service(stdin, stdout, argv[1]);
	return (0);
}

// void	service(FILE *in, FILE *out, char *docroot)
// {
// 	struct	HTTPRequest * rep;

// 	// inのストリームからリクエストを読み込む
// 	rep = read_request(in);
// 	// リクエストに対応するレスポンスを生成
// 	respond_to(rep, out, docroot);
// 	// リクエストのメモリを解放
// 	free_request(rep);
// }

// void	free_request(struct	HTTPRequest *rep)
// {
// 	struct	HTTPHeader *header;

// 	header = rep->headers;
// 	while (header)
// 	{
// 		h = header;
// 		header = header->next;
// 		free(h->name);
// 		free(h->value);
// 		free(h);
// 	}
// 	free(rep->method);
// 	free(rep->path);
// 	free(rep->body);
// 	free(rep);
// }

// struct HTTPRequest *read_request(FILE *in)
// {
// 	struct	HTTPRequest *rep;
// 	struct	HTTPHeader *header;
	
// 	// 書籍参考にx_malloc?を使用すると短くできるかも？
// 	rep = xmalloc(sizeof(struct	HTTPRequest));
// 	if (!rep)
// 		return (NULL);
//     // リクエストラインを読み込む
// 	read_rebquest_line(in, rep);
// 	rep->headers = NULL;
//     // ヘッダーを読み込む
// 	while (header = read_header(in))
// 	{
// 		header->next = rep->headers;
// 		rep->headers = header;
// 	}
//     // ボディのサイズを取得
// 	rep->body_size = content_length(rep);
// 	if (rep->body_size != 0)
// 	{
// 		if (rep->body_size > MAX_REQUEST_BODY_LENGTH)
// 			log_exit("request body too large");
// 		rep->body = xmalloc(rep->body_size);
// 		if (fread(rep->body, rep->body_size, 1, in) < 1)
// 			log_exit("failed to read request body");
// 	}
// 	else
// 		rep->body = NULL;
// 	return (rep);
// }

// void	read_request_line(struct HTTPRequest *rep, FILE *in)
// {
// 	char	buff[LINE_BUFF_SIZE];
// 	char	*p;
// 	char	*path;

//     // リクエストラインを1行読み込む
// 	if (!fgets(buff, LINE_BUFF_SIZE, in))
// 		log_exit("failed to read request line");
//     // 文字列buffから' 'が初めて出てくるポインタを取得
// 	p = strchr(buff, ' ');
// 	if (!p)
// 		log_exit("invalid request line");
// 	*p++ = '\0';
// 	rep->method = xmalloc(p - buff);
//     // buffをrep->methodにコピー
// 	strncpy(rep->method, buff);
// 	upcase(rep->method);
// 	path = p;
// 	p = strchr(p, ' ');
// 	if (!p)
// 		log_exit("invalid request line");
// 	*p++ = '\0';
// 	rep->path = xmalloc(p - path);
// 	strncpy(rep->path, path);
//     // 大文字小文字を区別せず、pとHTTP/1.を比較
// 	if (strncasecmp(p, "HTTP/1", strlen("HTTP/1.")) != 0)
// 		log_exit("invalid request line");
// 	p+ = strlrn("HTTP/1.");
// 	rep->protocol_minor_version = atoi(p);
// }

// struct	HTTPHeader *read_header(FILE *in)
// {
// 	struct	HTTPHeader *h;
// 	char	buff[LINE_BUFF_SIZE];
// 	char	*p;

// 	if (!fgets(buff, LINE_BUFF_SIZE, in))
// 		log_exit("failed to read header");
//     // 空行であるかどうか確認
// 	if (buff[0] == '\n') || (strncmp(buff, "\r\n") != 0)
// 		return (NULL);
// 	p = strchr(buff, ':');
// 	if (!p)
// 		log_exit("invalid header");
// 	*p++ = '\0';
// 	h = xmalloc(sizeof(struct HTTPHeader));
// 	h->name = xmalloc(p - buff);
// 	strncpy(h->name, buff);
//     // \tがpの先頭に何文字あるかを数え、その長さを取得
// 	p += strspn(p, " \t");
// 	h->value = xmalloc(strlen(p) + 1);
// 	strcpy(h->value, p);
// 	return (h);
// }

// // リクエストのエンティティボディのサイズを取得
// long	content_length(struct HTTPRequest *rep)
// {
// 	char	*val;
// 	long	len;

// 	val = lookup_header_field_value(rep, "Content-Length");
// 	if (!val)
// 		return (0);
// 	len = atol(val);
// 	if (len < 0)
// 		log_exit("invalid content length");
// 	return (len);
// }

// // ヘッダーフォールドの値を名前で検索
// char	*lookup_header_field_value(struct HTTPRequest *rep, char *name)
// {
// 	struct	HTTPHeader *h;

// 	h = rep->headers;
// 	while (h)
// 	{
// 		if (strcasecmp(h->name, name) == 0)
// 			return (h->value);
// 		h = h->next;
// 	}
// 	return (NULL);
// }


// struct FileInfo {
// 	char	*path;
// 	long	size;
// 	int		ok;
// };

// struct FileInfo *get_file_info(char *path, char *docroot)
// {
// 	struct FileInfo *info;
// 	struct stat	st;

// 	info = xmalloc(sizeof(struct FileInfo));
// 	info->path = build_fspath(docroot, path);
// }

// char	*build_fspath(char *docroot, char *urlpath)
// {
// 	char	*path;

// 	path = xmalloc(strlen(docroot) + strlen(urlpath) + 1);
// 	sprintf(path, "%s%s", docroot, urlpath);
// 	return (path);
// }

// void	respond_to(struct HTTPRequest *rep, FILE *out, char *docroot)
// {
// 	if (strcasecmp(rep->method, "GET") == 0)
// 		do_file_response(rep, out, docroot);
// 	else if (strcasecmp(rep->method, "HEAD") == 0)
// 		do_file_response(rep, out, docroot);
// 	else if (strcasecmp(rep->method, "POST") == 0)
// 		method_not_allowed(rep, out);
// 	else
// 		not_implemented(rep, out);
// }

// void	do_file_response(struct HTTPRequest *rep, FILE *out, char *docroot)
// {
// 	struct	FileInfo *info;
// 	int		fd;
// 	char	buf[BLOCK_BUF_SIZE];
// 	ssize_t	len;

// 	info = get_file_info(rep->path, docroot);
// 	if (info->ok)
// 	{
// 		free_file_info(info);
// 		not_found(rep, out);
// 		return;
// 	}
// 	output_common_headers(rep,out, "200 OK");
// 	fprintf(out, "Content-Length: %ld\r\n", info->size);
// 	fprintf(out, "Content-Type: %s\r\n", guess_content_type(info));
// 	fprintf(out, "\r\n");
// 	if (strcmp(rep->method, "HEAD") != 0)
// 	{
// 		fd = open(info->path, O_RDONLY);
// 		if (fd < 0)
// 			log_exit("failed to open file");
// 		for (;;)
// 		{
// 			len = read(fd, buf, BLOCK_BUF_SIZE);
// 			if (len < 0)
// 				log_exit("failed to read file");
// 			else if (len == 0)
// 				break;
// 			if (fwrite(buf, 1, len, out) < len)
// 				log_exit("failed to write file");
// 		}
// 		close(fd);
// 	}
// 	fflush(out);
// 	free_file_info(info);
// }

// # define TIME_BUF_SIZE 64

// void output_common_headers(struct HTTPRequest *rep, FILE *out, char *status)
// {
// 	time_t	t;
// 	struct	tm	*tm;
// 	char	time_buf[TIME_BUF_SIZE];

// 	t = time(NULL);
// 	tm = gmtime(&t);
// 	if (!tm)
// 		log_exit("failed to get time");
// 	strftime(time_buf, TIME_BUF_SIZE, "%a, %d %b %Y %H:%M:%S GMT", tm);
// 	fprintf(out, "HTTP/1.%d %s\r\n", HTTP_VERSION_MINOR, status);
// 	fprintf(out, "Date: %s\r\n", time_buf);
// 	fprintf(out, "Server: %s\r\n", SERVER_NAME);
// 	fprintf(out, "Connection: close\r\n");
// 	fprintf(out, "\r\n");
// }
