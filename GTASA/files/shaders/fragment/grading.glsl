
precision mediump float;

uniform sampler2D Diffuse;
varying mediump vec2 Out_Tex0;

uniform mediump vec4 RedGrade;
uniform mediump vec4 GreenGrade;
uniform mediump vec4 BlueGrade;

uniform int ExtGrafik_Sharpening;
uniform int ExtGrafik_HDR;
uniform int ExtGrafik_ColorCorrection;
uniform int ExtGrafik_Vignette;
uniform int ExtGrafik_ChromaticAberration;
uniform int ExtGrafik_ToneMapping;
uniform int ExtGrafik_PostProcessing;

vec3 ApplyGrade(vec4 color)
{
    vec3 result = color.rgb;

    if (ExtGrafik_ColorCorrection > 0)
    {
        result.r = dot(color, RedGrade);
        result.g = dot(color, GreenGrade);
        result.b = dot(color, BlueGrade);
    }

    return result;
}

vec3 Reinhard(vec3 color)
{
    return color / (vec3(1.0) + color);
}

vec3 ACES(vec3 color)
{
    return clamp(
        (color * (2.51 * color + 0.03)) /
        (color * (2.43 * color + 0.59) + 0.14),
        0.0,
        1.0
    );
}

vec3 Filmic(vec3 color)
{
    color = max(vec3(0.0), color - 0.004);
    return clamp(
        (color * (6.2 * color + 0.5)) /
        (color * (6.2 * color + 1.7) + 0.06),
        0.0,
        1.0
    );
}

void main()
{
    vec2 uv = Out_Tex0;
    vec4 source = texture2D(Diffuse, uv);

    vec3 color;

    if (ExtGrafik_ChromaticAberration > 0)
    {
        float amount =
            float(ExtGrafik_ChromaticAberration) * 0.0008;

        float red = texture2D(
            Diffuse,
            uv + vec2(amount, 0.0)
        ).r;

        float green = source.g;

        float blue = texture2D(
            Diffuse,
            uv - vec2(amount, 0.0)
        ).b;

        color = vec3(red, green, blue);
    }
    else
    {
        color = source.rgb;
    }

    color = ApplyGrade(vec4(color, source.a));

    if (ExtGrafik_HDR > 0)
        color *= 1.15;

    if (ExtGrafik_ToneMapping == 1)
        color = Reinhard(color);
    else if (ExtGrafik_ToneMapping == 2)
        color = ACES(color);
    else if (ExtGrafik_ToneMapping == 3)
        color = Filmic(color);

    if (ExtGrafik_Sharpening > 0)
    {
        vec2 pixel = vec2(0.0015);

        vec3 surrounding =
            texture2D(Diffuse, uv + vec2(pixel.x, 0.0)).rgb +
            texture2D(Diffuse, uv - vec2(pixel.x, 0.0)).rgb +
            texture2D(Diffuse, uv + vec2(0.0, pixel.y)).rgb +
            texture2D(Diffuse, uv - vec2(0.0, pixel.y)).rgb;

        surrounding *= 0.25;

        float strength =
            float(ExtGrafik_Sharpening) * 0.20;

        color += (color - surrounding) * strength;
    }

    if (ExtGrafik_Vignette > 0)
    {
        vec2 centered = uv - 0.5;
        float vignette =
            1.0 - dot(centered, centered) * 0.75;

        color *= clamp(vignette, 0.0, 1.0);
    }

    gl_FragColor = vec4(
        clamp(color, 0.0, 1.0),
        source.a
    );
}
