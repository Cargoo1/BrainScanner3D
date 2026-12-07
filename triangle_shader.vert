



#version 410

layout(location=0) in vec3 pos;
layout(location=1) in vec3 color;

uniform mat4 Obj2World;
uniform mat4 World2Camera;
uniform mat4 PerspectiveP;

out	vec3 v_color;

void	main()
{
	v_color = color;
	gl_Position = PerspectiveP * World2Camera * Obj2World * vec4(pos.x, pos.y, pos.z, 1.0f);
}
