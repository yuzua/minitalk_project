#ifndef SERVER_H
# define SERVER_H

# include <signal.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/types.h>

# define SIGACTION_ERROR -1
# define MAX_UTF8_LENGTH 4

typedef struct s_server_state
{
	char	buf[MAX_UTF8_LENGTH];
	int		bit;
	int		i;
	pid_t	active_pid;
	int		bytes_expected;
}	t_server_state;

extern t_server_state	g_server_state;

void	reset_server_state(void);
void	put_pid(pid_t pid);
void	set_signal_handler(struct sigaction *action);
void	rx_handler(int sig, siginfo_t *info, void *context);
void	apply_bit(int sig, unsigned char *ch, int bit);
void	finish_byte(void);
int		get_bytes_expected(unsigned char c);
void	safe_kill(pid_t pid, int sig);

#endif
