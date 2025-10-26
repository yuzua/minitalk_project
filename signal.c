#include "http.h"

void	install_signal_handlers(void)
{
	trap_signal(SIGPIPE, signal_exit);
}

void	trap_signal(int signal, sighandler_t handler)
{
	struct sigaction act;

	act.sa_handler = handler;
	sigemptyset(&act.sa_mask);
	act.sa_flags = SA_RESTART;
	if (sigaction(signal, &act, NULL) < 0)
		log_exit("failed to install signal handler");
}

void	signal_exit(int signal)
{
	log_exit("signal received");
}