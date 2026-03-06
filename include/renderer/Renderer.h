#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <cstdint>

class Shader;
class LineRenderer;
class Camera;
class Scene;

class Renderer
{
public:
    struct Stats { uint32_t drawCalls=0; float frameTimeMs=0.f; };

    Renderer();
    ~Renderer();

    void init(int width, int height);
    void shutdown();
    void beginFrame();
    void endFrame();
    void drawScene(const Scene& scene, const Camera& camera);
    void drawGrid (const Camera& camera);
    void drawViewCube(const Camera& camera);   // ← NEW
    void onResize(int width, int height);
    void setClearColor(const glm::vec4& color);
    void setWireframeOpacity(float t);
    void setGridOpacity(float t);
    void resetStats();
    const Stats& stats() const { return m_stats; }

    // Returns screen-space center of each cube face label (for ImGui overlay)
    // order: +X, -X, +Y, -Y, +Z, -Z
    struct FaceLabel { float x, y; const char* text; bool visible; };
    const FaceLabel* faceLabels() const { return m_faceLabels; }

private:
    void buildGeometry();
    void buildViewCube();

    // Grid / line geometry
    uint32_t m_gridVAO=0, m_gridVBO=0;
    uint32_t m_lineVAO=0, m_lineVBO=0;
    int      m_gridVertCount=0, m_lineVertCount=0;

    // View cube geometry
    uint32_t m_cubeVAO=0, m_cubeVBO=0, m_cubeEBO=0;
    uint32_t m_cubeEdgeVAO=0, m_cubeEdgeVBO=0, m_cubeEdgeEBO=0;
    int      m_cubeIdxCount=0, m_cubeEdgeIdxCount=0;

    // Shared shader program (pos+col → uVP)
    uint32_t m_program=0;
    int      m_vpLoc=-1;

    FaceLabel m_faceLabels[6]{};

    glm::vec4 m_clearColor={0.60f,0.60f,0.60f,1.f};
    float     m_gridOpacity=0.6f, m_wireOpacity=0.f;
    int       m_width=0, m_height=0;
    Stats     m_stats;

    // stubs for linker compat
    std::unique_ptr<Shader>       m_gridShader;
    std::unique_ptr<LineRenderer> m_lineRenderer;
};
