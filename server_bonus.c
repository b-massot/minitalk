/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   server_bonus.c                                      :+:    :+:           */
/*                                                      +:+                   */
/*   By: bmassot <marvin@42.fr>                        +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/01/15 13:57:11 by bmassot        #+#    #+#                */
/*   Updated: 2026/01/15 13:57:14 by bmassot        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>

static void	handler(int sig, siginfo_t *info, void *context)
{
	static int	c;
	static int	bit;

	(void)context;
	c <<= 1;
	if (sig == SIGUSR1)
		c |= 1;
	bit++;
	if (bit == 8)
	{
		if (c == '\0')
		{
			write(1, "\n", 1);
			kill(info->si_pid, SIGUSR1);
		}
		else
			write(1, (const void *)&c, 1);
		c = 0;
		bit = 0;
	}
}

int	main(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = &handler;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	sa.sa_flags = SA_SIGINFO | SA_RESTART;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	ft_printf("SERVER PROCESS ID | %d\n", getpid());
	while (1)
		pause();
}
