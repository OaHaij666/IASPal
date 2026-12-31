float3 albedo = Base.Sample(BaseSampler, Uv).rgb;
float3 planar = Sun - HeadU.xyz * dot(Sun, HeadU.xyz);
float planarLength = length(planar);
planar /= max(planarLength, 1e-4);

float2 faceUv = float2(dot(planar, HeadR.xyz) < 0 ? 1 - Uv.x : Uv.x, Uv.y);
float distanceField = dot(FaceSDF.Sample(FaceSDFSampler, faceUv).rg, float2(0.5, 0.5));
float threshold = 0.5 - 0.5 * clamp(dot(planar, HeadF.xyz), -1, 1);
float softness = max(0.035, fwidth(distanceField));
float shadow = 1 - smoothstep(threshold - softness, threshold + softness, distanceField);

float geometry = FaceMask.Sample(FaceMaskSampler, Uv).g * HasFaceMask;
// Fade out the directional pattern when the sun is overhead or unavailable.
shadow *= (1 - geometry) * smoothstep(0.05, 0.25, planarLength);
return albedo * lerp(1, float3(0.66, 0.59, 0.62), shadow);
