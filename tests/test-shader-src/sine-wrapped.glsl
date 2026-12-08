#version 450

layout(binding = 0, std430) readonly buffer X_BUF { float x[]; };
layout(binding = 1, std430) writeonly buffer Y_BUF { float y[]; };

precise float pointwise_impl(float t)
{
	return sin(t);
}

void main()
{
	uint gid = gl_GlobalInvocationID.x;
	y[gid] = pointwise_impl(x[gid]);
}
