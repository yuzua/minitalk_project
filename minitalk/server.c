#include "server.h"

t_server_state	g_server_state;

void	reset_server_state(void)
{
	int	k;

	g_server_state.bit = 7;
	g_server_state.i = 0;
	g_server_state.active_pid = 0;
	g_server_state.bytes_expected = 0;
	k = 0;
	while (k < MAX_UTF8_LENGTH)
	{
		g_server_state.buf[k] = 0;
		k++;
	}
}

int	main(void)
{
	pid_t				pid;
	struct sigaction	action;

	pid = getpid();
	put_pid(pid);
	write(1, "\n", 1);
	set_signal_handler(&action);
	reset_server_state();
	while (1)
	{
		if (g_server_state.active_pid != 0)
		{
			usleep(500000);
			if (kill(g_server_state.active_pid, 0) == -1)
				reset_server_state();
		}
		else
			pause();
	}
	return (0);
}

void	put_pid(pid_t pid)
{
	if (pid < 0)
		write(1, "-", 1);
	if (pid < 0)
		pid *= -1;
	if (pid >= 10)
		put_pid(pid / 10);
	write(1, &"0123456789"[pid % 10], 1);
}

void	safe_kill(pid_t pid, int sig)
{
	if (kill(pid, sig) == -1)
		exit(1);
}
