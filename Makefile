SRCS = main.cpp \
	   Render.cpp \
	   Object.cpp \
	   debug_utils.cpp 

INCLUDES = Render.h \
		   Utils.h \
		   Object.h \
		   debug_utils.h


CFLAGS = -Wall -Werror -Wextra -I./glm/
LINKFLAGS= -lglfw -lGL -ldl
CC = c++
OBJS = ${SRCS:.cpp=.o}
RM = rm -f
NAME = brainscanner

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(LINKFLAGS) -o $(NAME)

%.o: %.cpp $(INCLUDES)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

debug: CFLAGS += -g3 -DDEBUG=1
debug: $(NAME)

re: fclean all
