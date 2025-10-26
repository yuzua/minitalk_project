#include "server.h"

void	apply_bit(int sig, unsigned char *ch, int bit)
{
	if (sig == SIGUSR1)
		*ch |= (1u << bit);
	else if (sig == SIGUSR2)
		*ch &= ~(1u << bit);
}

void	finish_byte(void)
{
	unsigned char	current_byte;

	current_byte = (unsigned char)g_server_state.buf[g_server_state.i];
	if (g_server_state.bytes_expected == 0)
	{
		g_server_state.bytes_expected = get_bytes_expected(current_byte);
		if (g_server_state.bytes_expected == 0)
		{
			reset_server_state();
			return ;
		}
	}
	if ((g_server_state.i + 1) == g_server_state.bytes_expected)
	{
		write(1, g_server_state.buf, g_server_state.bytes_expected);
		if (current_byte == '\0')
			reset_server_state();
		else
		{
			g_server_state.bytes_expected = 0;
			g_server_state.i = 0;
		}
		return ;
	}
	g_server_state.i++;
}

int	get_bytes_expected(unsigned char c)
{
	if ((c & 0x80) == 0)
		return (1);
	if ((c & 0xE0) == 0xC0)
		return (2);
	if ((c & 0xF0) == 0xE0)
		return (3);
	if ((c & 0xF8) == 0xF0)
		return (4);
	return (0);
}
