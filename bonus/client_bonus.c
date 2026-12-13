/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moelgham <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 22:14:26 by moelgham          #+#    #+#             */
/*   Updated: 2025/03/22 22:14:32 by moelgham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

int	ft_atoi(const char *str)
{
	int		sign;
	long	res;

	sign = 1;
	res = 0;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str && (*str >= '0' && *str <= '9'))
	{
		if (res > (INT_MAX / 10) || \
		(res == INT_MAX / 10 && (*str - '0') > (INT_MAX % 10)))
			return (-1);
		res = res * 10 + (*str - '0');
		str++;
	}
	if (*str)
		return (-1);
	return ((int)(res * sign));
}

void	ft_atob(int pid, char c)
{
	int	bit;
	int	mask;

	bit = 0;
	while (bit < 8)
	{
		mask = (0x01 << bit);
		if ((c & mask) != 0)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		usleep(500);
		bit++;
	}
}

void	signal_handler_bonus(int sig)
{
	if (sig == SIGUSR1)
	{
		ft_printf("✅The message has been received.waiting for new messages\n");
	}
}

int	validate_input(int argc, char **argv)
{
	int	pid;

	if (argc != 3)
	{
		ft_printf("❌ Usage: %s <server_pid> <message>\n", argv[0]);
		return (-1);
	}
	pid = ft_atoi(argv[1]);
	if (pid <= 0 || pid >= INT_MAX)
	{
		ft_printf("❌ Invalid server PID\n");
		return (-1);
	}
	if (kill(pid, 0) == -1)
	{
		ft_printf("❌ Error: Process with PID %d does not exist\n", pid);
		return (-1);
	}
	if (argv[2][0] == '\0')
	{
		ft_printf("❌ Error: Cannot send an empty message!\n");
		return (-1);
	}
	return (pid);
}

int	main(int argc, char **argv)
{
	int	pid;
	int	i;

	pid = validate_input(argc, argv);
	if (pid == -1)
		return (1);
	i = 0;
	while (argv[2][i] != '\0')
	{
		ft_atob(pid, argv[2][i]);
		i++;
	}
	signal_handler_bonus(SIGUSR1);
	ft_atob(pid, '\0');
	return (0);
}
