


#version 410

in vec3 o_color;
in vec3 p_normal;
in vec3 p_pos;
out	vec4 frag_color;
uniform vec3 l_pos;
uniform vec3 l_color;

void	main()
{
	vec3	norm = normalize(p_normal);
	vec3	light_dir = normalize(l_pos - p_pos);
	float	diffuse = max(dot(norm, light_dir), 0.0);
	vec3	diff = diffuse * l_color;
	vec3	result = (diff + 0.2) * o_color;
	frag_color = vec4(result, 1.0f);
}
