/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   client.c                                            :+:    :+:           */
/*                                                      +:+                   */
/*   By: bmassot <marvin@42.fr>                        +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/01/15 13:56:46 by bmassot        #+#    #+#                */
/*   Updated: 2026/01/15 13:56:48 by bmassot        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>

static void	send_char(pid_t pid, unsigned char c)
{
	int	i;

	i = 7;
	while (i >= 0)
	{
		if ((c >> i) & 1)
		{
			if (kill(pid, SIGUSR1) == -1)
				exit(1);
		}
		else
		{
			if (kill(pid, SIGUSR2) == -1)
				exit(1);
		}
		usleep(500);
		i--;
	}
}

int	main(int argc, char *argv[])
{
	pid_t			pid;
	unsigned char	*msg;
	int				i;

	if (argc != 3)
	{
		ft_printf("Error, format is: %s <PID> <MESSAGE>\n", argv[0]);
		return (1);
	}
	pid = (pid_t)ft_atoi(argv[1]);
	if (pid <= 0)
	{
		ft_printf("Error: invalid PID\n");
		return (1);
	}
	msg = (unsigned char *)argv[2];
	i = 0;
	while (msg[i])
	{
		send_char(pid, msg[i]);
		i++;
	}
	send_char(pid, '\0');
	return (0);
}
