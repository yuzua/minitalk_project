#include "server.h"

void	rx_handler(int sig, siginfo_t *info, void *context)
{
	pid_t	sender;

	(void)context;
	if (info == NULL || info->si_pid <= 0)
		return ;
	if (g_server_state.active_pid == 0)
		g_server_state.active_pid = info->si_pid;
	if (info->si_pid != g_server_state.active_pid)
		return ;
	sender = info->si_pid;
	apply_bit(sig, (unsigned char *)&g_server_state.buf[g_server_state.i],
		g_server_state.bit);
	if (--g_server_state.bit < 0)
	{
		g_server_state.bit = 7;
		finish_byte();
	}
	safe_kill(sender, SIGUSR1);
}

void	set_signal_handler(struct sigaction *action)
{
	sigemptyset(&action->sa_mask);
	action->sa_sigaction = rx_handler;
	action->sa_flags = SA_SIGINFO;
	if (sigaction(SIGUSR1, action, NULL) == SIGACTION_ERROR)
		exit(1);
	if (sigaction(SIGUSR2, action, NULL) == SIGACTION_ERROR)
		exit(1);
}
