#include "client.h"

void	set_signal_handler(struct sigaction *action)
{
	sigemptyset(&action->sa_mask);
	action->sa_sigaction = ack_handler;
	action->sa_flags = SA_SIGINFO;
	if (sigaction(SIGUSR1, action, NULL) == SIGACTION_ERROR)
		write_error();
	if (sigaction(SIGUSR2, action, NULL) == SIGACTION_ERROR)
		write_error();
}

void	ack_handler(int sig, siginfo_t *info, void *context)
{
	(void)sig;
	(void)context;
	if (info->si_pid != g_client_state.server_pid)
		write_error();
	g_client_state.ack_received = 1;
}
