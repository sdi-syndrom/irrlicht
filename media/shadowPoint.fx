// shadowPoint.fx - Point Light Shadow Map (Cube Map)
// Erste Pass: Rendert die Szene aus Sicht des Punktlichts in eine Cube-Map
// Zweite Pass: Nutzt die Cube-Map für Schattenberechnung

// ===== SCRIPT METADATA =====
float Script : STANDARDSGLOBAL <
    string UIWidget = "none";
    string ScriptClass = "scene";
    string ScriptOrder = "preprocess";
    string ScriptOutput = "color";
    string Script = "Technique=Main;";
> = 0.8;

// ===== GLOBALS =====
float4x4 World : WORLD;
float4x4 View : VIEW;
float4x4 Projection : PROJECTION;
float3   LightPos : Position < string Object = "PointLight0"; > ;
float3   CameraPos : CameraPosition;

// WICHTIG: Verwende eine Annotation, damit der Compiler den Parameter nicht wegoptimiert!
float    LightRadius < string UIName = "Light Radius"; > = 200.0f;

// Material-Eigenschaften
float4   MaterialDiffuse = float4(0.8, 0.8, 0.8, 1.0);
float4   MaterialSpecular = float4(1.0, 1.0, 1.0, 1.0);
float    SpecularPower = 32.0;  // Glanz-Intensität

// Diffuse-Textur
texture DiffuseTexture < string ResourceType = "2D"; > ;
sampler2D DiffuseSampler = sampler_state
{
    Texture = <DiffuseTexture>;
    MinFilter = LINEAR;
    MagFilter = LINEAR;
    MipFilter = LINEAR;
    AddressU = WRAP;
    AddressV = WRAP;
};

// Cube-Map als Render-Target
texture shadowCubeMap : ENVIRONMENT <
    string TextureType = "CUBE";
    int Width = 512;
    int Height = 512;
    int Depth = 6; // 6 Cube-Faces
    string Format = "R32F";
>;

samplerCUBE shadowCubeSampler = sampler_state
{
    Texture = <shadowCubeMap>;
    MinFilter = POINT;
    MagFilter = POINT;
    MipFilter = POINT;
    AddressU = CLAMP;
    AddressV = CLAMP;
    AddressW = CLAMP;
};

// ===== PASS 1: Shadow-Map generieren (wird 6x aufgerufen für Cube-Faces) =====
struct VS_SHADOWMAP_OUTPUT
{
    float4 Pos : POSITION;
    float4 WorldPos : TEXCOORD0;
};

VS_SHADOWMAP_OUTPUT ShadowMapVS(float4 Pos : POSITION)
{
    VS_SHADOWMAP_OUTPUT output;

    // Transform zur Welt
    output.WorldPos = mul(Pos, World);

    // Transform zu Clip-Space (aus Sicht des Lichts)
    float4 viewPos = mul(output.WorldPos, View);
    output.Pos = mul(viewPos, Projection);

    return output;
}

float4 ShadowMapPS(VS_SHADOWMAP_OUTPUT input) : COLOR
{
    // Berechne Abstand von Lichtquelle
    float3 lightToFrag = input.WorldPos.xyz - LightPos;
    float distance = length(lightToFrag);

    // Normalisiere auf [0,1] (basierend auf Lichtreichweite)
    float depth = distance / LightRadius;

    // === DEBUG: Visualisiere die Tiefe ===
    // Wenn depth > 1.0 → Die Objekte sind zu weit weg (LightRadius zu klein!)
    // Wenn depth immer ~0.0 → LightPos ist falsch
    
    // Speichere Tiefe in R-Kanal (sollte zwischen 0.0 und 1.0 sein!)
    return float4(depth, depth, depth, 1.0);
}

// ===== PASS 2: Szene mit Schatten rendern =====
struct VS_SCENE_OUTPUT
{
    float4 Pos : POSITION;
    float3 Normal : TEXCOORD0;
    float3 WorldPos : TEXCOORD1;
    float2 TexCoord : TEXCOORD2;
};

VS_SCENE_OUTPUT SceneVS(
    float4 Pos : POSITION, 
    float3 Normal : NORMAL, 
    float2 TexCoord : TEXCOORD0  // Optional, falls nicht vorhanden wird (0,0) verwendet
)
{
    VS_SCENE_OUTPUT output;

    // Weltposition berechnen
    float4 worldPos = mul(Pos, World);
    
    // Transformiere für die Kamera (View/Projection)
    float4 viewPos = mul(worldPos, View);
    output.Pos = mul(viewPos, Projection);
    
    // Speichere Weltposition
    output.WorldPos = worldPos.xyz;
    
    // Transformiere Normale zur Welt
    output.Normal = mul(Normal, (float3x3)World);
    
    // Textur-Koordinaten durchreichen (oder default (0,0) wenn nicht vorhanden)
    output.TexCoord = TexCoord;

    return output;
}

float4 ScenePS(VS_SCENE_OUTPUT input) : COLOR
{
    // Weltposition ist bereits korrekt
    float3 worldPos = input.WorldPos;
    
    // Normalisiere die interpolierte Normale
    float3 N = normalize(input.Normal);
    
    // Vektor vom Fragment zum Licht
    float3 lightToFrag = worldPos - LightPos;
    float lightDistance = length(lightToFrag);
    float currentDepth = lightDistance / LightRadius;
    
    // Licht-Richtung
    float3 L = -normalize(lightToFrag);
    
    // View-Richtung (für Specular)
    float3 V = normalize(CameraPos - worldPos);
    
    // Half-Vector für Blinn-Phong
    float3 H = normalize(L + V);

    // Sample die Cube-Map für Schatten
    float3 sampleDir = normalize(lightToFrag);
    float shadowMapDepth = texCUBE(shadowCubeSampler, sampleDir).r;

    // Schatten-Test
    float bias = 0.005;
    float shadow = (currentDepth + bias > shadowMapDepth) ? 0.0 : 1.0;
    //float shadow = (currentDepth - bias > shadowMapDepth) ? 0.0 : 1.0;

    //return float4(shadow, shadow, shadow, 1.0); // DEBUG: Visualisiere Schattenwert

    // Entfernungs-Attenuation (quadratisch)
    float attenuation = 1.0 - clamp(currentDepth, 0.0, 1.0);
    attenuation *= attenuation;

    // Sample Diffuse-Textur (falls vorhanden)
    float4 texColor = tex2D(DiffuseSampler, input.TexCoord);
    
    // Fallback auf Material-Farbe falls Textur schwarz/fehlt
    if (length(texColor.rgb) < 0.01)
        texColor = texColor = float4(0.9, 0.9, 0.9, 1.0);;
    
    // === BELEUCHTUNGSBERECHNUNG (Blinn-Phong) ===
    
    // Ambient
    float3 ambient = float3(0.145, 0.145, 0.145) * texColor.rgb;
    
    // Diffuse
    float NdotL = max(dot(N, L), 0.0);
    float3 diffuse = texColor.rgb * NdotL * attenuation * 1.5;
    
    // Specular (Blinn-Phong) - Nur wenn Licht auf Oberfläche scheint
    float NdotH = max(dot(N, H), 0.0);
    float specularIntensity = pow(NdotH, SpecularPower) * step(0.0, NdotL);  // step verhindert Specular auf Rückseiten
    float3 specular = MaterialSpecular.rgb * specularIntensity * attenuation * 0.8;  // Reduzierte Intensität
    
    // === DEBUG: Teste verschiedene Werte ===
    // return float4(1.0, 0.0, 0.0, 1.0);  // ROT → Shader läuft!
    // return float4(N * 0.5 + 0.5, 1.0);  // Normalen-Visualisierung
    //return float4(shadowMapDepth, shadowMapDepth, shadowMapDepth, 1.0);  // Cube-Map
    
    // Finale Farbe: Ambient + (Diffuse + Specular) * Shadow
    float3 color = ambient + (diffuse + specular) * shadow;
    
    return float4(color, 1.0);
}

// ===== TECHNIQUE =====
technique Main
<
    string Script =
    "RenderColorTarget0=shadowCubeMap;"
    "Pass=ShadowPass;"
    "RenderColorTarget0=;"
    "Pass=ScenePass;";
>
{
    // Pass 1: Shadow-Map (wird 6x für Cube-Faces ausgeführt)
    pass ShadowPass
        <
        string Script = "Draw=Geometry;";
        >
        {
            VertexShader = compile vs_3_0 ShadowMapVS();
            PixelShader = compile ps_3_0 ShadowMapPS();
            ZEnable = true;
            ZWriteEnable = true;
        }

        // Pass 2: Szene mit Schatten
        pass ScenePass
            <
            string Script = "Draw=Geometry;";
            >
            {
                VertexShader = compile vs_3_0 SceneVS();
                PixelShader = compile ps_3_0 ScenePS();
                ZEnable = true;
                ZWriteEnable = true;
            }
}
