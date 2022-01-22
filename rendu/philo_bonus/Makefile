# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2021/12/24 13:51:13 by rahmed            #+#    #+#              #
#    Updated: 2022/01/22 23:39:11 by rahmed           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	libphilosophers.a

#LIBFT_DIR	=	libft
#LIBFT_LIB	=	libft.a

SRCS		=	philosophers_bonus.c \
				timing_bonus.c \
				useful_bonus.c \
				threading_bonus.c \
				state_bonus.c
#SRCSB		=

MSRC		= 	philosophers_bonus.c

#CHECKER 	=

NB_PHILOSOPHERS		=	4
TIME_TO_DIE_MS		=	410
TIME_TO_EAT_MS		=	200
TIME_TO_SLEEP_MS	=	200
NB_EACH_PHILO_EAT	=	20

#ARG		=	${NB_PHILOSOPHERS} ${TIME_TO_DIE_MS} ${TIME_TO_EAT_MS} ${TIME_TO_SLEEP_MS}
ARG		=	${NB_PHILOSOPHERS} ${TIME_TO_DIE_MS} ${TIME_TO_EAT_MS} ${TIME_TO_SLEEP_MS} ${NB_EACH_PHILO_EAT}

OBJS		=	${SRCS:.c=.o}
#OBJSB		=	${SRCSB:.c=.o}

CC			=	gcc
THREAD		=	-lpthread
RM			=	rm -f
AR			=	ar rcs
CFLAGS		=	-Wall -Wextra -Werror
FSFLAGS		=	-fsanitize=address
#MACOS12	=	MallocNanoZone=0

HEADER		=	-I.
LDFLAGS		=	-L.

TARGET_SRV	=	philo_bonus
#TARGET_CLT	=

TXT_RED		=	\033[1;31m
TXT_GREEN	=	\033[1;32m
TXT_YELLOW	=	\033[1;33m
TXT_BLUE	=	\033[1;34m
TXT_MAGENTA	=	\033[1;35m
TXT_CYAN	=	\033[1;36m
BCK_RED		=	\033[0;41m
BCK_GREEN	=	\033[0;42m
BCK_YELLOW	=	\033[0;43m
BCK_BLUE	=	\033[0;44m
BCK_MAGENTA	=	\033[0;45m
BCK_CYAN	=	\033[0;46m
FANCY_RESET	=	\033[0m

%.o			:	%.c
				@echo "${TXT_BLUE}"
				${CC} -c ${CFLAGS} -o $@ $< ${HEADER}
				@echo "${FANCY_RESET}"

${NAME}		:	${OBJS}
#				@echo "${TXT_GREEN}"
#				make all -C ${LIBFT_DIR}
#				@echo "${TXT_CYAN}"
#				cp ${LIBFT_DIR}/${LIBFT_LIB} ${NAME}
				@echo "${TXT_YELLOW}"
				${AR} ${NAME} ${OBJS}
				make exec
				@echo "${FANCY_RESET}"

all			:	${NAME}
#bonus 		:

clean		:
				@echo "${TXT_YELLOW}"
				@echo "\n~~~~~~~~~~ CLEAN ~~~~~~~~~~"
				@echo "${TXT_RED}"
				${RM} ${OBJS}
#				${RM} ${OBJSB}
#				@echo "${TXT_GREEN}"
#				make clean -C ${LIBFT_DIR}
				@echo "$(FANCY_RESET)"

fclean		:
				@echo "${TXT_YELLOW}"
				@echo "\n~~~~~~~~~~ FCLEAN ~~~~~~~~~~"
				@echo "${TXT_RED}"
				${RM} ${OBJS}
#				${RM} ${OBJSB}
				@echo "${TXT_MAGENTA}"
				${RM} ${NAME}
#				@echo "${TXT_GREEN}"
#				make fclean -C ${LIBFT_DIR}
				@echo "$(FANCY_RESET)"

re			:	fclean all

.PHONY		:	all clean fclean re norm flush exec test
############### PARTIE TEST ###############
test		:
				make all
				@echo "${TXT_YELLOW}"
				@echo "\n~~~~~~~~~~   TEST    ~~~~~~~~~~"
				@echo "${TXT_RED}"
#				./${TARGET_SRV}
				@echo "${TXT_BLUE}"
				./${TARGET_SRV} ${ARG}
#				./${TARGET_SRV} ${ARG} | ${CHECKER} ${ARG}
#				./${TARGET_SRV} ${ARG} | wc -l
#				./${TARGET_SRV} ${ARG} | cat -e
				@echo "${FANCY_RESET}"

#macos12		:	${MACOS12}

exec		:	${NAME}
				@echo "${TXT_YELLOW}"
				@echo "\n~~~~~~~~~~ COMPILATION ~~~~~~~~~~"
				@echo "${TXT_GREEN}"
#				${CC} ${CFLAGS} ${LDFLAGS} ${NAME} ${MSRC} -o ${TARGET_SRV}
#				${CC} ${CFLAGS} ${LDFLAGS} ${FSFLAGS} ${NAME} ${MSRC} -o ${TARGET_SRV}
				${CC} ${CFLAGS} ${LDFLAGS} ${NAME} ${MSRC} -o ${TARGET_SRV} ${THREAD}
#				${CC} ${CFLAGS} ${LDFLAGS} ${FSFLAGS} ${NAME} ${MSRC} -o ${TARGET_SRV} ${THREAD}
				@echo "${FANCY_RESET}"

norm		:
				@echo "${TXT_YELLOW}"
				@echo "\n~~~~~~~~~~ CHECK NORM ~~~~~~~~~~"
				@echo "${TXT_GREEN}"
#				norminette ${LIBFT_DIR}/*.c -R CheckForbiddenSourceHeader
#				norminette ${LIBFT_DIR}/*.h -R CheckDefine
				@echo "${TXT_CYAN}"
				norminette *.c -R CheckForbiddenSourceHeader
				norminette *.h -R CheckDefine
				@echo "${FANCY_RESET}"

flush		:	fclean
				@echo "${TXT_YELLOW}"
				@echo "\n~~~~~~~~~~ Extra-CLEANING  ~~~~~~~~~~"
				@echo "${TXT_RED}"
				${RM} ${TARGET_SRV}
#				${RM} ${TARGET_CLT}
				${RM} .DS_STORE
				${RM} *.out
				${RM} *.a
				${RM} -R *.dSYM
				@echo "${FANCY_RESET}"
###########################################
