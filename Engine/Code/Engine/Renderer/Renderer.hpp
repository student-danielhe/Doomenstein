#pragma once
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/Vertex_PCU.hpp"
#include "Engine/Core/Vertex_PCUTBN.hpp"
#include <vector>
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine//Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Game/EngineBuildPreferences.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "ConstantBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#define DX_SAFE_RELEASE(dxObject) {if ((dxObject) != nullptr) {(dxObject)->Release();(dxObject) = nullptr;}}
#if defined (OPAQUE)
#undef OPAQUE
#endif
enum class VertexType {
	VERTEX_PCU,
	VERTEX_PCUTBN,
	COUNT
};
//using namespace std;
class Window;
class Texture;
class Image;
struct RendererConfig {
	Window* m_window = nullptr;
};

enum class BlendMode
{
	ALPHA,
	ADDITIVE,
	OPAQUE,
	COUNT
};

enum class SamplerMode
{
	POINT_CLAMP,
	BILINEAR_WRAP,
	COUNT
};

enum class RasterizerMode 
{
	SOLID_CULL_NONE,
	SOLID_CULL_BACK,
	WIREFRAME_CULL_NONE,
	WIREFRAME_CULL_BACK,
	COUNT
};

enum class DepthMode 
{
	DISABLED,
	READ_ONLY_ALWAYS,
	READ_ONLY_LESS_EQUAL,
	READ_WRITE_LESS_EQUAL,
	COUNT
};
struct ModelConstants
{
	Mat44 ModelToWorldTransform;
	float ModelColor[4];
};
struct LightConstants {
	Vec3 SunDirection = Vec3(2.f, 1.f, -1.f);
	float SunIntensity = .85f;
	float AmbientIntensity = .35f;
};
static const int k_modelConstantsSlot = 3;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;
struct ID3D11RenderTargetView;
struct ID3D11RasterizerState;
struct ID3D11BlendState;
struct ID3D11SamplerState;
struct ID3D11DepthStencilState;
struct ID3D11DepthStencilView;
struct ID3D11Texture2D;
class Renderer
{
public:
	Renderer(RendererConfig const& rendererConfig);
	~Renderer();
	void Startup();
	void BeginFrame();
	void EndFrame(); 
	void Shutdown();

	void ClearScreen(Rgba8 const& clearColor);
	void BeginCamera(Camera const& camera);
	void EndCamera(Camera const& camera);
	void DrawVertexArray(int numVertex, Vertex_PCU const* vertexes, bool drawindexed = false, int numIndexes=0, unsigned int const* indexes=nullptr);

	//------------------------------------------------------------------------------------------------
	Texture* CreateOrGetTextureFromFile(char const* imageFilePath);
	BitmapFont* CreateOrGetBitmapFont(char const* imageFilePath);
	
	Texture* CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData);
	void BindTexture(Texture* texture);

	void DrawVertexArray(std::vector<Vertex_PCU> const& verts);
	void DrawVertexArray(std::vector<Vertex_PCU> const& verts,  std::vector<unsigned int> indexes);
	Texture* GetTextureForFileName(char const* imageFilePath);
	void SetBlendMode(BlendMode blendMode);

	Shader* CreateShader(char const* shaderName, char const* shaderSource, VertexType vertexType=VertexType::VERTEX_PCU);
	Shader* CreateShader(char const* shaderName, VertexType vertexType = VertexType::VERTEX_PCU);
	bool CompileShaderToByteCode(std::vector<unsigned char>& outByteCode, char const* name, char const* source, char const* entryPoint, char const* target);
	void BindShader(Shader* shader);
	void SetModelConstants(
		const Mat44& modelToWOrldTransform = Mat44(),
		const Rgba8& modelColor = Rgba8(255, 255, 255));

	void Set2DDefault();

	VertexBuffer* CreateVertexBuffer(const unsigned int size, unsigned int stride);
	IndexBuffer* CreateIndexBuffer(const unsigned int size, unsigned int stride);
private:
	//functions
	Texture* CreateTextureFromFile(char const* imageFilePath);
	Texture* CreateTextureFromImage(Image* image);
	const Texture* m_defaultTexture = nullptr;
private:
	RendererConfig m_config;
	std::vector<Texture*> m_loadedTextures;
	Texture* m_currentTexture;
public:
	Shader* m_defaultShader = nullptr;
	Shader* m_diffuseShader = nullptr;
protected:
	ID3D11Device* m_device = nullptr;
	ID3D11DeviceContext* m_deviceContext = nullptr;
	IDXGISwapChain* m_swapChain = nullptr;
	ID3D11RenderTargetView* m_renderTargetView = nullptr;
	
	std::vector<Shader*> m_loadedShaders;
	Shader* m_currentShader = nullptr;
	VertexBuffer* m_defaultVBO = nullptr;
	VertexBuffer* m_currentVBO = nullptr;
	ConstantBuffer* m_cameraCBO = nullptr;
	ConstantBuffer* m_modelCBO = nullptr;
	ConstantBuffer* m_LightCBO = nullptr;
	IndexBuffer* m_currentIBO = nullptr;
	//---------------------------------------------------------------
	ID3D11BlendState* m_blendState = nullptr;
	BlendMode m_desiredBlendMode = BlendMode::ALPHA;
	ID3D11BlendState* m_blendStates[(int)(BlendMode::COUNT)] = {};

	ID3D11RasterizerState* m_rasterizerState = nullptr;
	RasterizerMode m_desiredRasterizerMode = RasterizerMode::SOLID_CULL_NONE;
	ID3D11RasterizerState* m_rasterizerStates[(int)RasterizerMode::COUNT] = {};


	ID3D11SamplerState* m_samplerState = nullptr;
	SamplerMode m_desiredSamplerMode = SamplerMode::POINT_CLAMP;
	ID3D11SamplerState* m_samplerStates[(int)(SamplerMode::COUNT)] = {};

	ID3D11Texture2D* m_depthStencilTexture = nullptr;
	ID3D11DepthStencilView* m_depthStencilDSV = nullptr;
	ID3D11DepthStencilState* m_depthStencilState = nullptr;
	DepthMode m_desiredDepthMode = DepthMode::READ_WRITE_LESS_EQUAL;
	ID3D11DepthStencilState* m_depthStencilStates[(int)(DepthMode::COUNT)] = {};
//-----------------------------------------------------------------------
	
	


	void CopyCPUToGPU(const void* data, unsigned int size, VertexBuffer* vbo);
	void BindVertexBuffer(VertexBuffer* vbo);

	void DrawVertexBuffer(VertexBuffer* vbo, unsigned int vertexCount);
	void DrawIndexedVertexBuffer(VertexBuffer* vbo, IndexBuffer* ibo, unsigned vertexCount);

	ConstantBuffer* CreateConstantBuffer(const unsigned int size);
	void CopyCPUToGPU(const void* data, unsigned int size, ConstantBuffer* cbo);
	void BindConstantBuffer(int slot, ConstantBuffer* cbo);
	//Blend
	void SetStatesIfChanged();
public:
	void SetSampleMode(SamplerMode sampleMode);
	void SetRasterizerMode(RasterizerMode rasterizerMode);
	void SetDepthMode(DepthMode depthMode);
	void SetBuffers(VertexBuffer* vbo = nullptr, IndexBuffer* ibo = nullptr);

	void SetLightConstants(Vec3 direction, float sunItnesity, float ambientIntensity);
	
};