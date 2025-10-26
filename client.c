#include "http.h"

void	free_request(struct HTTPRequest *rep)
{
	struct HTTPHeader *header;
	struct HTTPHeader *h;

	header = rep->headers;
	while (header)
	{
		h = header;
		header = header->next;
		free(h->name);
		free(h->value);
		free(h);
	}
	free(rep->method);
	free(rep->path);
	free(rep->body);
	free(rep);
}

struct HTTPRequest *read_request(FILE *in)
{
	struct HTTPRequest *rep;
	struct HTTPHeader *header;

	rep = xmalloc(sizeof(struct HTTPRequest));
	read_request_line(rep, in);
	rep->headers = NULL;
	while ((header = read_header(in)) != NULL)
	{
		header->next = rep->headers;
		rep->headers = header;
	}
	rep->body_size = content_length(rep);
	if (rep->body_size != 0)
	{
		if (rep->body_size > MAX_REQUEST_BODY_LENGTH)
			log_exit("request body too large");
		rep->body = xmalloc(rep->body_size);
		if (fread(rep->body, rep->body_size, 1, in) != 1)
			log_exit("failed to read request body");
	}
	else
		rep->body = NULL;
	return rep;
}

void	read_request_line(struct HTTPRequest *rep, FILE *in)
{
	char	buff[LINE_BUFF_SIZE];
	char	*p;
	char	*path;

	if (!fgets(buff, LINE_BUFF_SIZE, in))
		log_exit("failed to read request line");
	p = strchr(buff, ' ');
	if (!p)
		log_exit("invalid request line");
	*p++ = '\0';
    rep->method = xmalloc(p - buff);
    strcpy(rep->method, buff);
    upcase(rep->method);
    path = p;
    p = strchr(path, ' ');
	if (!p)
		log_exit("invalid request line");
	*p++ = '\0';
    rep->path = xmalloc(p - path);
    strcpy(rep->path, path);
	if (strncasecmp(p, "HTTP/1.", strlen("HTTP/1.")) != 0)
		log_exit("invalid request line");
	p += strlen("HTTP/1.");
	rep->protocol_minor_version = atoi(p);
}

struct HTTPHeader *read_header(FILE *in)
{
    struct HTTPHeader *h;
    char buff[LINE_BUFF_SIZE];
    char *p;

    if (!fgets(buff, LINE_BUFF_SIZE, in))
        log_exit("failed to read request header field: %s");
    if ((buff[0] == '\n') || (strcmp(buff, "\r\n") == 0))
        return NULL;
    p = strchr(buff, ':');
    if (!p)
        log_exit("parse error on request header field: %s");
    *p++ = '\0';
    h = xmalloc(sizeof(struct HTTPHeader));
    h->name = xmalloc(p - buff);
    strcpy(h->name, buff);
    p += strspn(p, " \t"); 
    h->value = xmalloc(strlen(p) + 1);
    strcpy(h->value, p);
    return (h);
}

long	content_length(struct HTTPRequest *rep)
{
	char *val;
	long len;

	val = lookup_header_field_value(rep, "Content-Length");
	if (!val)
		return 0;
	len = atol(val);
	if (len < 0)
		log_exit("invalid content length");
	return len;
}

char	*lookup_header_field_value(struct HTTPRequest *rep, char *name)
{
	struct HTTPHeader *h;

	h = rep->headers;
	while (h)
	{
		if (strcasecmp(h->name, name) == 0)
			return h->value;
		h = h->next;
	}
	return NULL;
}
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

// int	main(int argc, char **argv)
// {
// 	if (argc != 2)
// 	{
//         // 引数の数確認
// 		write(1, "Usage: ./a.out <file>\n", 22);
// 		return (1);
// 	}
// 	// シグナルの補足
// 	install_signal_handlers();
// 	// サービスの提供
// 	service(stdin, stdout, argv[1]);
// 	return (0);
// }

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
