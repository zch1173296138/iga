//#version 450 core
//layout(points) in;
////layout (triangle_strip) out;
//layout (points) out;
//
////layout(location = 0) in int FontSize[];
//layout(location = 0)in VS_OUT {
//    mat4 view;
//    mat4 proj;
//} gs_in[];
//
//layout(location = 0) out vec2 TexCoord;
////uniform mat4 view;
//uniform vec3 gCameraPos = vec3(0.0, 0.0, 3.5f);
//void main() {
//    vec3 Pos = gl_in[0].gl_Position.xyz;
//    vec3 CameraToPoint = normalize(Pos - gCameraPos);
//    vec3 up = vec3(0.0, 1.0, 1.0);
//    vec3 right = cross(up, CameraToPoint);
//
//    // bottom left
//    gl_Position = gs_in[0].proj * gs_in[0].view * vec4(Pos, 1.0);
//    TexCoord = vec2(0.0, 0.0);
//    EmitVertex();
//
//
//    // top left
//    Pos.y += 0.01;
//    gl_Position = gs_in[0].proj * gs_in[0].view * vec4(Pos, 1.0);
//    TexCoord = vec2(0.0, 1.0);
//    EmitVertex();
//
//    // bottom right
//    Pos.y -= 0.01;
//    Pos += right * 0.01;
//    gl_Position =gs_in[0].proj * gs_in[0].view * vec4(Pos, 1.0);
//    TexCoord = vec2(1.0, 0.0);
//    EmitVertex();
//
//    // top right
//    Pos.y += 0.01;
//    gl_Position = gs_in[0].proj * gs_in[0].view * vec4(Pos, 1.0);
//    TexCoord = vec2(1.0, 1.0);
//    EmitVertex();
//
//    EndPrimitive();
//}
