#if !defined(COMMON_HLSL_DEFINES_H)
#define COMMON_HLSL_DEFINES_H

//conditional flag for host vs hlsl
#if defined(__cplusplus)
    #include <render/backend/dx12/CustomHLSLTypes.h>
#endif

// Flags: bit 0 = silhouette, 1 = discontinuity, 2 = intersection, 3 = conservative
static const uint FLAG_SILHOUETTE           = 1u << 0;
static const uint FLAG_DISCONTINUITY        = 1u << 1;
static const uint FLAG_INTERSECTION         = 1u << 2;
static const uint FLAG_CONSERVATIVE         = 1u << 3;
static const uint FLAG_FALSE_INTERSECTION   = 1u << 4;
static const uint FLAG_CLEARED_PREV         = 1u << 5;   // occlusion test 1: current surface hid the previous extent, stored offsets were cleared
static const uint FLAG_OCCLUDED             = 1u << 6;   // occlusion test 2: previous surface hid the current extent, new offsets were rejected
static const uint FLAG_DEPTH_TEST_PASSED    = 1u << 7;   // fragment depth <= stored depth


struct
#if defined(__cplusplus)
  alignas(16)
#endif 
EdgeDebugData
{
    uint    flags; uint adjNormalSource; uint _padFlags1; uint _padFlags2; // 16B (nice header); adjNormalSource: 1 = GS adjacency, 0 = faceNormal2 estimate
    float4  edgeCoordinates[3];                   // 48B  //encodes start and end  coords for each intersecting edge
    float4  triangleCoordinates[3];               // 48B (store xyz, w=0/1)
    float   coverageValue;                        // 16B total
    float   extentValue;                          // +
    float   extentFramebuffer;                    // 4B
    float   depthValue;                           // +
    
    float   depthFramebuffer;                     // 4B
    float   depthDelta;                           // 4B
    float   E_prime;                              // 4B
    float  __pad0;                                // 4B

	float4  adjExtentFramebuffer;                 // 16B
	float4  adjDepthFramebuffer;                  // 16B
    float4  adjDepthDeltas;                       // 16B
    float4  adjTriPlaneValues;                    // 16B
    float4  eraaOffsets;                          // 16B
    float4  barycentricCoords;                    // 16B
    
    uint2   readPixelPosition;                    // 8B
    uint    intersectionPixelID;                  // 4B
	uint   _pad3;                                 // 4B
    float4  interceptsAndArea;                    // 16B
	float4  depthDeltas0; 					      // 16B
	float4  depthDeltas1;                         // 16B
	float4  depthDeltas2;                         // 16B
	float4  vertexNormalsVS[3];                   // 48B  xyz = view-space vertex normal (as stored), w = dot(normalize(n), V)
	float4  faceNormalVS;                         // 16B  xyz = view-space face normal (as stored),   w = dot(normalize(n), V)
	float4  adjFaceNormalsVS[3];                  // 48B  [i] = face across edge i (v_i -> v_i+1), xyz = view space, w = dot(normalize(n), V)
	float4  viewVectorVS;                         // 16B  xyz = V = -normalize(posView) (fragment -> eye), w = |posView| (distance to eye)
	float4  rangeData;                            // 16B  x = R (view units), y = range NDC min, z = range NDC max
	float4  extentData;                           // 16B  x = extent NDC min, y = extent NDC max, z = NDC depth (unmerged)
	float4  occlusionData;                        // 16B  x = previous extent (before any clear), y = previous depth + Range (stored), z/w unused
};

struct  
#if defined(__cplusplus)
  alignas(16)
#endif 
  GeneralDebugData
    {
	 uint2  pixelPositionCurrent;      //Mouse hovered pixel
	 uint2  pixelPositionSelected;     //Left click selected pixel
	 float4 pixelColorValue;           //RGBA
     float3 pixelNormal;
     float  pixelDepthValue;
     float2 padder;
    };

struct 
#if defined(__cplusplus)
  alignas(256)
#endif 
  ConstantBufferEntry
  {
      float4x4  viewProjMatrix;      // 64
      float4x4  viewMatrix;          // 64  (128)
      float4x4  projMatrix;          // 64  (192)
      float4x4  inverseProjMatrix;   // 64  (256)
      float2    resolution;          // 8   (264)

	  uint2     debugPixel;          // 8   (272)
      float4x4  normalMatrix;        // 64  (336)  inverse-transpose of viewMatrix (world -> view for normals)
      float4x4  projNormalMatrix;    // 64  (400)  inverse-transpose of the upper 3x3 of projMatrix (view -> clip xyz for normals)
      float     rangeScale;          // 4   (404)  scales the range spread (NDC offset) before the occlusion tests
      float     rangeBias;           // 4   (408)  absolute NDC margin added to the range
      float     rangeHeatLogMin;     // 4   (412)  range heat map: log10 of the spread mapped to the cold end
      float     rangeHeatLogMax;     // 4   (416)  range heat map: log10 of the spread mapped to the hot end
      uint      rangeHeatLinear;     // 4   (420)  range heat map: 1 = linear scale between the two bounds, 0 = log scale
      uint      rangeHeatBands;      // 4   (424)  range heat map: 1 = stepped colour bands, 0 = smooth ramp
      uint      rangeHeatMode;       // 4   (428)  heat map pass: 0 = Range heat map, 1 = depth match map
      float     depthMatchLogTol;    // 4   (432)  depth match map: log10 of the NDC tolerance counted as a match
      uint      depthMatchFaceNormal;// 4   (436)  depth match map: 1 = P/Q from the face normal, 0 = from the interpolated vertex normal
      float     _pad[13];            // 13 * 4 = 52 -> 488, alignas(256) pads to 512 bytes
  };

struct
#if defined(__cplusplus)
      alignas(16)
#endif 
  ResolveDebugData
  {
    float4 pixelColor;
    float4 offsets;
    float4 edgeTypeInfo;
    float4 pad0;
};

#endif // COMMON_HLSL_DEFINES_H
