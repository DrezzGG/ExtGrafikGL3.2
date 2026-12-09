
precision mediump float;

uniform sampler2D Diffuse;
varying mediump vec2 Out_Tex0;
varying mediump float Out_Z;

uniform mediump vec4 RedGrade;
uniform mediump vec4 GreenGrade;
uniform mediump vec4 BlueGrade;

uniform int ExtGrafik_Bloom;

vec4 ApplyColorGrade(vec4 color)
{
    color.r = dot(color, RedGrade);
    color.g = dot(color, GreenGrade);
    color.b = dot(color, BlueGrade);
    return color;
}

void main()
{
    vec2 texel = vec2(0.001, 0.001) * max(Out_Z, 1.0);

    vec4 center = texture2D(Diffuse, Out_Tex0);

    if (ExtGrafik_Bloom <= 0)
    {
        gl_FragColor = ApplyColorGrade(center);
        return;
    }

    vec4 blur = center * 0.227027;

    blur += texture2D(
        Diffuse,
        Out_Tex0 + vec2(texel.x * 1.384615, 0.0)
    ) * 0.19324325;

    blur += texture2D(
        Diffuse,
        Out_Tex0 - vec2(texel.x * 1.384615, 0.0)
    ) * 0.19324325;

    blur += texture2D(
        Diffuse,
        Out_Tex0 + vec2(0.0, texel.y * 1.384615)
    ) * 0.19324325;

    blur += texture2D(
        Diffuse,
        Out_Tex0 - vec2(0.0, texel.y * 1.384615)
    ) * 0.19324325;

    float strength = float(ExtGrafik_Bloom) * 0.10;

    vec4 result = mix(
        center,
        blur,
        clamp(strength, 0.0, 0.30)
    );

    gl_FragColor = ApplyColorGrade(result);
}
