


#version 410

in vec3 obj_color;
in vec3 normal_world;
in vec3 frag_pos;
out	vec4 frag_color;
uniform vec3 light_pos;
uniform vec3 light_color;

void	main()
{
	vec3	norm = normalize(normal_world);
	vec3	light_dir = normalize(light_pos - frag_pos);
	float	diffuse = max(dot(norm, light_dir), 0.0);
	vec3	diff = diffuse * light_color;
	vec3	result = (diff + 0.1) * obj_color;
	frag_color = vec4(result, 1.0f);
}
