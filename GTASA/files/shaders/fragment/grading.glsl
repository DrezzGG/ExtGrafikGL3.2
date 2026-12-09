
#extension GL_OES_standard_derivatives : enable
precision mediump float;

uniform sampler2D Diffuse;
varying mediump vec2 Out_Tex0;

uniform mediump vec4 RedGrade;
uniform mediump vec4 GreenGrade;
uniform mediump vec4 BlueGrade;

uniform int ExtGrafik_AAMethod;
uniform int ExtGrafik_FXAAQuality;
uniform int ExtGrafik_Sharpening;
uniform int ExtGrafik_HDR;
uniform int ExtGrafik_ColorCorrection;
uniform int ExtGrafik_Vignette;
uniform int ExtGrafik_ChromaticAberration;
uniform int ExtGrafik_ToneMapping;
uniform int ExtGrafik_PostProcessing;

float Luma(vec3 color)
{
    return dot(color, vec3(0.299, 0.587, 0.114));
}

vec3 ApplyFXAA(vec2 uv, vec2 pixel, int quality)
{
    vec3 center = texture2D(Diffuse, uv).rgb;
    vec3 north = texture2D(Diffuse, uv + vec2(0.0, pixel.y)).rgb;
    vec3 south = texture2D(Diffuse, uv - vec2(0.0, pixel.y)).rgb;
    vec3 east = texture2D(Diffuse, uv + vec2(pixel.x, 0.0)).rgb;
    vec3 west = texture2D(Diffuse, uv - vec2(pixel.x, 0.0)).rgb;

    float lc = Luma(center);
    float ln = Luma(north);
    float ls = Luma(south);
    float le = Luma(east);
    float lw = Luma(west);

    float lumaMin = min(lc, min(min(ln, ls), min(le, lw)));
    float lumaMax = max(lc, max(max(ln, ls), max(le, lw)));
    float contrast = lumaMax - lumaMin;

    float threshold = quality == 1 ? 0.125 :
                     quality == 2 ? 0.083 : 0.055;

    if (contrast < max(threshold, lumaMax * 0.10))
        return center;

    vec2 direction;
    direction.x = -((ln + ls) - 2.0 * lc);
    direction.y = ((le + lw) - 2.0 * lc);

    float reduce = max(
        (ln + ls + le + lw) * 0.03125,
        0.0078125
    );

    float reciprocal =
        1.0 / (min(abs(direction.x), abs(direction.y)) + reduce);

    direction = clamp(
        direction * reciprocal,
        vec2(-8.0),
        vec2(8.0)
    ) * pixel;

    vec3 blendA = 0.5 * (
        texture2D(Diffuse, uv + direction * (1.0 / 3.0 - 0.5)).rgb +
        texture2D(Diffuse, uv + direction * (2.0 / 3.0 - 0.5)).rgb
    );

    if (quality >= 2)
    {
        vec3 blendB = blendA * 0.5 + 0.25 * (
            texture2D(Diffuse, uv - direction * 0.5).rgb +
            texture2D(Diffuse, uv + direction * 0.5).rgb
        );

        float lb = Luma(blendB);

        if (lb < lumaMin || lb > lumaMax)
            return blendA;

        return blendB;
    }

    return blendA;
}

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

    // Dynamic pixel size based on actual texture-coordinate derivatives.
    vec2 pixel = max(abs(dFdx(uv)), abs(dFdy(uv)));
    pixel = max(pixel, vec2(0.000001));

    vec4 source = texture2D(Diffuse, uv);

    // FXAA
    if (ExtGrafik_AAMethod == 1 &&
        ExtGrafik_FXAAQuality > 0)
    {
        source.rgb = ApplyFXAA(
            uv,
            pixel,
            ExtGrafik_FXAAQuality
        );
    }

    vec3 color = source.rgb;

    // Post-processing master switch
    if (ExtGrafik_PostProcessing > 0)
    {
        // Chromatic Aberration
        if (ExtGrafik_ChromaticAberration > 0)
        {
            float amount =
                float(ExtGrafik_ChromaticAberration) *
                pixel.x * 0.8;

            float red = texture2D(
                Diffuse,
                uv + vec2(amount, 0.0)
            ).r;

            float blue = texture2D(
                Diffuse,
                uv - vec2(amount, 0.0)
            ).b;

            color = vec3(red, color.g, blue);
        }

        // Color Correction
        color = ApplyGrade(vec4(color, source.a));

        // HDR intensity approximation
        if (ExtGrafik_HDR > 0)
            color *= 1.15;

        // Tone Mapping
        if (ExtGrafik_ToneMapping == 1)
            color = Reinhard(color);
        else if (ExtGrafik_ToneMapping == 2)
            color = ACES(color);
        else if (ExtGrafik_ToneMapping == 3)
            color = Filmic(color);

        // Sharpening
        if (ExtGrafik_Sharpening > 0)
        {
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

        // Vignette
        if (ExtGrafik_Vignette > 0)
        {
            vec2 centered = uv - 0.5;

            float vignette =
                1.0 - dot(centered, centered) * 0.75;

            color *= clamp(vignette, 0.0, 1.0);
        }
    }

    gl_FragColor = vec4(
        clamp(color, 0.0, 1.0),
        source.a
    );
}
