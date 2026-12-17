SRCS = main.cpp \
	   Render.cpp \
	   Mesh.cpp \
	   debug_utils.cpp \
	   Camera.cpp \
	   tiny_obj_c.c

INCLDS_DIR = ./includes

INCLUDES = $(INCLDS_DIR)/Render.hpp \
		   $(INCLDS_DIR)/Utils.hpp \
		   $(INCLDS_DIR)/Mesh.hpp \
		   $(INCLDS_DIR)/debug_utils.hpp \
		   $(INCLDS_DIR)/Camera.hpp


CFLAGS = -Wall -Werror -Wextra -I./glm/ -I$(INCLDS_DIR)/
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
