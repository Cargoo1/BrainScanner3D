SRCS = main.cpp \
	   Render.cpp \
	   Mesh.cpp \
	   debug_utils.cpp \
	   Camera.cpp \
	   Model.cpp \
	   Shader.cpp \
	   RenderError.cpp \
	   Scene.cpp \
	   Light.cpp

INCLDS_DIR = ./includes

NIFTI_LIB = ./nifti_clib/niftilib/libniftiio.a

INCLUDES = $(INCLDS_DIR)/Render.hpp \
		   $(INCLDS_DIR)/Utils.hpp \
		   $(INCLDS_DIR)/Mesh.hpp \
		   $(INCLDS_DIR)/debug_utils.hpp \
		   $(INCLDS_DIR)/Camera.hpp \
		   $(INCLDS_DIR)/tiny_obj_loader.h \
		   $(INCLDS_DIR)/Mesh.hpp \
		   $(INCLDS_DIR)/Model.hpp \
		   $(INCLDS_DIR)/Shader.hpp \
		   $(INCLDS_DIR)/RenderError.hpp \
		   $(INCLDS_DIR)/Scene.hpp \
		   $(INCLDS_DIR)/Light.hpp 


CFLAGS = -Wall -Werror -Wextra -I./glm/ -I$(INCLDS_DIR)/
LINKFLAGS= -lglfw -lGL -ldl
CC = c++
OBJS = ${SRCS:.cpp=.o}
RM = rm -f
NAME = brainscanner

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(NIFTI_LIB) $(LINKFLAGS) -o $(NAME)

%.o: %.cpp $(INCLUDES)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

debug: CFLAGS += -g3 -DDEBUG=1
debug: $(NAME)

re: fclean all
