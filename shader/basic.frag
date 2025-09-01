#version 450 core

out vec4 out_color;
in vec2 p;

ivec2 frag_coord = ivec2(gl_FragCoord.xy);

vec2 p0 = vec2(0.01, 0.99);
uniform vec2 p1;
vec2 p2 = vec2(0.99, 0.01);

float dot2( vec2 v ) { return dot(v,v); }
float cro( vec2 a, vec2 b ) { return a.x*b.y-a.y*b.x; }
float sdBezier(vec2 p, vec2 v0, vec2 v1, vec2 v2)
{
	vec2 i = v0 - v2;
    vec2 j = v2 - v1;
    vec2 k = v1 - v0;
    vec2 w = j-k;

	v0-= p; v1-= p; v2-= p;
    
	float x = cro(v0, v2);
    float y = cro(v1, v0);
    float z = cro(v2, v1);

	vec2 s = 2.0*(y*j+z*k)-x*i;

    float r =  (y*z-x*x*0.25)/dot2(s);
    float t = clamp( (0.5*x+y+r*dot(s,w))/(x+y+z),0.0,1.0);
    
    vec2 d = v0+t*(k+k+t*w);
	return length(d);
}

void main() {
  out_color = vec4(0.0, 0.0, 0.0, 1.0);

  float d = sdBezier(p, p0, p1, p2);
  if(d < 0.001)
  out_color = vec4(1.0, 1.0, 1.0, 1.0);
}