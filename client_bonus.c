/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   client_bonus.c                                      :+:    :+:           */
/*                                                      +:+                   */
/*   By: bmassot <marvin@42.fr>                        +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/01/15 13:56:34 by bmassot        #+#    #+#                */
/*   Updated: 2026/01/15 13:56:37 by bmassot        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>

static void	ack_handler(int sig)
{
	(void)sig;
	ft_printf("Message reçu par le serveur! ✅\n");
	exit(0);
}

static void	send_char(pid_t pid, unsigned char c)
{
	int	i;

	i = 7;
	while (i >= 0)
	{
		if ((c >> i) & 1)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		usleep(500);
		i--;
	}
}

int	main(int argc, char **argv)
{
	struct sigaction	sa;
	pid_t				pid;
	char				*msg;
	int					i;

	if (argc != 3)
		return (ft_printf("Usage: %s <PID> <MESSAGE>\n", argv[0]));
	pid = (pid_t)ft_atoi(argv[1]);
	if (pid <= 0)
		return (ft_printf("Error: invalid PID\n"));
	sa.sa_handler = ack_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sigaction(SIGUSR1, &sa, NULL);
	msg = argv[2];
	i = 0;
	while (msg[i])
		send_char(pid, (unsigned char)msg[i++]);
	send_char(pid, '\0');
	while (1)
		pause();
	return (0);
}
