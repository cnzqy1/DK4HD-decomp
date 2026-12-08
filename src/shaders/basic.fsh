struct SPSInput {
	float4 vPos     : SV_Position;
	float4 vColor   : COLOR;
	float2 texCoord : TEXCOORD0;
};

uniform Texture2D    g_texture : register(t0);
uniform SamplerState g_sampler : register(s0);

float4 main( SPSInput In ) : SV_Target
{
	float4 color;
	color = g_texture.Sample( g_sampler, In.texCoord );
	return color;
}
