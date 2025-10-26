#include "client.h"

t_client_state	g_client_state;

int	main(int argc, char*argv[])
{
	struct sigaction	action;

	if (argc != 3)
		write_error();
	g_client_state.server_pid = ft_atoi(argv[1]);
	if (g_client_state.server_pid <= 0)
		write_error();
	g_client_state.ack_received = 0;
	set_signal_handler(&action);
	send_message(g_client_state.server_pid, argv[2]);
	send_end_message(g_client_state.server_pid);
	return (0);
}

void	send_message(pid_t pid, char *message)
{
	int	i;
	int	j;

	i = 0;
	j = 1;
	while (message[i])
	{
		while (j <= CHAR_BIT)
		{
			if ((message[i] >> (CHAR_BIT - j)) & 1)
				safe_kill(pid, SIGUSR1);
			else
				safe_kill(pid, SIGUSR2);
			if (wait_ack() == 0)
				continue ;
			j++;
		}
		j = 1;
		i++;
	}
}

int	wait_ack(void)
{
	int	timer;

	timer = 0;
	while (!g_client_state.ack_received)
	{
		usleep(50);
		timer++;
		if (timer > 20000)
			return (0);
	}
	g_client_state.ack_received = 0;
	return (1);
}

void	send_end_message(pid_t pid)
{
	int	i;

	i = 1;
	while (i <= CHAR_BIT)
	{
		safe_kill(pid, SIGUSR2);
		if (wait_ack() == 0)
			continue ;
		i++;
	}
}
