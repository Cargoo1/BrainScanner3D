SRCS = main.cpp \
	   Render.cpp 

INCLUDES = Render.h \
		   Utils.h 

CFLAGS = -Wall -Werror -Wextra
LINKFLAGS= -lglfw -lvulkan
CC = c++
OBJS = ${SRCS:.cpp=.o}
RM = rm -f
NAME = vulkan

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
