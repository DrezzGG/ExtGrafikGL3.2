
precision mediump float;

uniform sampler2D Diffuse;
varying mediump vec2 Out_Tex0;
varying mediump float Out_Z;

uniform int ExtGrafik_Bloom;
uniform int ExtGrafik_BloomStrength;
uniform int ExtGrafik_GaussianBlur;

void main()
{
    vec2 texel = vec2(0.0015) * max(Out_Z, 1.0);

    vec4 center = texture2D(Diffuse, Out_Tex0);

    vec4 blur = center * 0.227027;

    blur += texture2D(
        Diffuse,
        Out_Tex0 + vec2(texel.x * 1.384615, 0.0)
    ) * 0.316216;

    blur += texture2D(
        Diffuse,
        Out_Tex0 - vec2(texel.x * 1.384615, 0.0)
    ) * 0.316216;

    blur += texture2D(
        Diffuse,
        Out_Tex0 + vec2(0.0, texel.y * 1.384615)
    ) * 0.316216;

    blur += texture2D(
        Diffuse,
        Out_Tex0 - vec2(0.0, texel.y * 1.384615)
    ) * 0.316216;

    if (ExtGrafik_GaussianBlur <= 0)
        blur = center;

    if (ExtGrafik_Bloom <= 0)
        blur = center;

    float strength =
        float(ExtGrafik_BloomStrength) * 0.01;

    gl_FragColor = mix(
        center,
        blur,
        clamp(strength, 0.0,
1.0)
    );
}
