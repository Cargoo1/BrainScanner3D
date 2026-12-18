



#version 410

layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;
layout(location=3) in vec3 color;

uniform mat4 Obj2World;
uniform mat4 World2Camera;
uniform mat4 PerspectiveP;

out	vec3 o_color;
out vec3 p_normal;
out vec3 p_pos;

void	main()
{
	o_color = color;
	p_normal = normal;
	gl_Position = PerspectiveP * World2Camera * Obj2World * vec4(pos.x, pos.y, pos.z, 1.0f);
	p_pos = vec3(Obj2World * vec4(pos, 1.0f));
}
