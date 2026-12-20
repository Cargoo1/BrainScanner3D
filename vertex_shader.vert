



#version 410

layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;
layout(location=3) in vec3 color;

uniform mat4 ModelM;
uniform mat3 ModelNM;
uniform mat4 World2Camera;
uniform mat4 PerspectiveP;

out	vec3 obj_color;
out vec3 normal_world;
out vec3 frag_pos;

void	main()
{
	obj_color = color;
	normal_world = ModelNM * normal;
	gl_Position = PerspectiveP * World2Camera * ModelM * vec4(pos.x, pos.y, pos.z, 1.0f);
	frag_pos = vec3(ModelM * vec4(pos, 1.0f));
}
