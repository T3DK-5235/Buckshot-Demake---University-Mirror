//#version 330 core 

//out
varying vec2 TexCoord;
//in
attribute vec2 fileTextCoord;
attribute vec3 position;

//Transforms
uniform mat4 model;

//Camera location
uniform mat4 view;

//FOV
uniform mat4 projection;


void main()
{ 
    gl_Position = projection * view * model * vec4(position.x, position.y, position.z, 1.0f);
    TexCoord = vec2(fileTextCoord.x, fileTextCoord.y);
}