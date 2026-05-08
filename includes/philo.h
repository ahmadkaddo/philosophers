#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_philo	t_philo;

typedef struct s_sim
{
	int					nb_philos;
	int					time_to_die;
	int					time_to_eat;
	int					time_to_sleep;
	int					must_eat;
	long				start_time;
	int					stop_sim;
	pthread_mutex_t		print_lock;
	pthread_mutex_t		stop_lock;
	pthread_mutex_t		start_lock;
	pthread_mutex_t		*forks;
	int					forks_init;
	int					philos_init;
	int					print_init;
	int					stop_init;
	int					start_init;

	t_philo				*philos;
}						t_sim;

typedef struct s_philo
{
	int					id;
	pthread_t			thread;
	int					meals_eaten;
	long				last_meal;
	int					is_full;
	pthread_mutex_t		meal_lock;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	t_sim				*sim;
}						t_philo;

int						start_parsing(int ac, char **av, t_sim *sim);
int						start_init(t_sim *sim);
long					get_time_ms(void);
void					ft_sleep(long time_in_ms, t_sim *sim);
void					clean_sim(t_sim *sim);
void					print_status(t_philo *philo, char *msg);
void					*routine(void *arg);
void					*ft_monitor(void *arg);
int						sim_stopped(t_sim *sim);
int	lock_fork(t_philo *p, pthread_mutex_t *fork);
#endif
