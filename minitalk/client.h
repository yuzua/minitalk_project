#ifndef CLIENT_H
# define CLIENT_H

# include <signal.h>
# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include <sys/types.h>

# define SIGACTION_ERROR -1

typedef struct s_client_state
{
	volatile sig_atomic_t	ack_received;
	pid_t					server_pid;
}	t_client_state;

extern t_client_state	g_client_state;

void	write_error(void);
int		ft_atoi(const char *nptr);
void	set_signal_handler(struct sigaction *action);
void	send_message(pid_t pid, char *message);
void	ack_handler(int sig, siginfo_t *info, void *context);
int		wait_ack(void);
void	send_end_message(pid_t pid);
void	safe_kill(pid_t pid, int sig);

#endif
