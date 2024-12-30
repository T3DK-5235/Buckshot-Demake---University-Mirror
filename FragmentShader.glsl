//#version 330 core

//in
varying vec2 TexCoord;


uniform sampler2D texture;

void main()
{
    vec4 textureColour = texture2D(texture, TexCoord);
    //gl_FragColor
    gl_FragColor = textureColour;
}       