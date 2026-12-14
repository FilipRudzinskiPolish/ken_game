#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

uniform float frame;
uniform float frameCount;

uniform float flipX;

out vec4 finalColor;

void main()
{
    vec2 uv = fragTexCoord;

    if(flipX > 0.5)
    {
        uv.x = 1.0 - uv.x;
    }
    uv.x = (uv.x + frame) / frameCount;
    
    vec4 texColor = texture(texture0, uv);

    finalColor = texColor * colDiffuse * fragColor;
}