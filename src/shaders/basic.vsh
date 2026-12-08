#pragma pack_matrix(row_major)

struct SVSInput {
	float4 vPos      : POSITION;
	float4 vColor    : COLOR;
	float2 texCoord0 : TEXCOORD0;
};

struct SVSOutput {
	float4 vPos     : SV_Position;
	float4 vColor   : COLOR;
	float2 texCoord : TEXCOORD0;
	float2 vClip    : SV_ClipDistance; // ユーザクリッププレーンのテスト結果
};

uniform float4x4 g_matL2C;

// ユーザクリッププレーン (パラメータ名はKTGLGraphで決められている)
float4 ksgClipPlane[2];

SVSOutput main( SVSInput In )
{
	SVSOutput Out;

	Out.vPos     = mul( In.vPos, g_matL2C );
	Out.vColor   = In.vColor;
	Out.texCoord = In.texCoord0;

	// ユーザクリッププレーン判定
	Out.vClip.x = dot(ksgClipPlane[0], Out.vPos);
	Out.vClip.y = dot(ksgClipPlane[1], Out.vPos);

	return Out;
}
