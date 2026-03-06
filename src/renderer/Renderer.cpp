#include "renderer/Renderer.h"
#include "scene/Camera.h"
#include "scene/Scene.h"
#include "core/OpenGL.h"
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <vector>

#include "renderer/Shader.h"
#include "renderer/LineRenderer.h"

// ── Embedded GLSL ─────────────────────────────────────────────────────────────
static const char* VS = R"GLSL(
#version 410 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec4 aCol;
uniform mat4 uVP;
out vec4 vCol;
void main(){ vCol=aCol; gl_Position=uVP*vec4(aPos,1.0); }
)GLSL";

static const char* FS = R"GLSL(
#version 410 core
in vec4 vCol; out vec4 oCol;
void main(){ oCol=vCol; }
)GLSL";

// ── Shader helpers ─────────────────────────────────────────────────────────────
static uint32_t compileShader(GLenum type, const char* src)
{
    uint32_t id = glCreateShader(type);
    glShaderSource(id,1,&src,nullptr); glCompileShader(id);
    int ok; glGetShaderiv(id,GL_COMPILE_STATUS,&ok);
    if(!ok){ char l[512]; glGetShaderInfoLog(id,512,nullptr,l);
             std::cerr<<"[Shader] "<<l<<"\n"; }
    return id;
}
static uint32_t linkProgram(uint32_t vs,uint32_t fs)
{
    uint32_t id=glCreateProgram();
    glAttachShader(id,vs); glAttachShader(id,fs); glLinkProgram(id);
    int ok; glGetProgramiv(id,GL_LINK_STATUS,&ok);
    if(!ok){ char l[512]; glGetProgramInfoLog(id,512,nullptr,l);
             std::cerr<<"[Program] "<<l<<"\n"; }
    glDeleteShader(vs); glDeleteShader(fs);
    return id;
}

// ── Vertex struct ──────────────────────────────────────────────────────────────
struct Vtx { float x,y,z, r,g,b,a; };

static uint32_t makeVAO(const std::vector<Vtx>& v, uint32_t& vbo)
{
    uint32_t vao;
    glGenVertexArrays(1,&vao); glGenBuffers(1,&vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,v.size()*sizeof(Vtx),v.data(),GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vtx),(void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1,4,GL_FLOAT,GL_FALSE,sizeof(Vtx),(void*)(3*sizeof(float)));
    glBindVertexArray(0);
    return vao;
}

// ─────────────────────────────────────────────────────────────────────────────
Renderer::Renderer()  = default;
Renderer::~Renderer() { shutdown(); }

void Renderer::init(int width, int height)
{
    m_width=width; m_height=height;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.5f);

    uint32_t vs=compileShader(GL_VERTEX_SHADER,VS);
    uint32_t fs=compileShader(GL_FRAGMENT_SHADER,FS);
    m_program=linkProgram(vs,fs);
    m_vpLoc=glGetUniformLocation(m_program,"uVP");
    std::cout<<"[Renderer] program="<<m_program<<" uVP="<<m_vpLoc<<"\n";

    buildGeometry();
    buildViewCube();
    std::cout<<"[Renderer] Init OK "<<width<<"x"<<height<<"\n";
}

// ── Grid + demo lines ──────────────────────────────────────────────────────────
void Renderer::buildGeometry()
{
    std::vector<Vtx> g;
    auto push=[&](float x0,float y0,float x1,float y1,float r,float gr,float b){
        g.push_back({x0,y0,0,r,gr,b,1}); g.push_back({x1,y1,0,r,gr,b,1});
    };
    for(int i=-10;i<=10;i++){
        if(i==0) continue;
        float f=(float)i; float br=i%5==0?0.45f:0.22f;
        push(f,-10,f,10, br,br,br); // lines parallel to Y
        push(-10,f,10,f, br,br,br); // lines parallel to X
    }
    // X axis = red, Y axis = green, Z handled by View Cube
    push(-10,0,10,0, 0.82f,0.20f,0.20f); // X red
    push(0,-10,0,10, 0.20f,0.72f,0.20f); // Y green
    m_gridVertCount=(int)g.size();
    m_gridVAO=makeVAO(g,m_gridVBO);

    std::vector<Vtx> l={
        {-2,-2,0, 0.3f,0.85f,0.65f,1},{ 2,-2,0, 0.3f,0.85f,0.65f,1},
        { 2,-2,0, 0.3f,0.85f,0.65f,1},{ 0, 2,0, 0.3f,0.85f,0.65f,1},
        { 0, 2,0, 0.3f,0.85f,0.65f,1},{-2,-2,0, 0.3f,0.85f,0.65f,1},
        // Z axis line going up
        { 0, 0,0, 0.20f,0.50f,0.90f,1},{ 0, 0,3, 0.20f,0.50f,0.90f,1},
    };
    m_lineVertCount=(int)l.size();
    m_lineVAO=makeVAO(l,m_lineVBO);
}

// ── View Cube geometry ─────────────────────────────────────────────────────────
void Renderer::buildViewCube()
{
    // Half-size cube, faces colored like Alias:
    //  +Y top    = light blue-gray
    //  -Y bottom = dark gray
    //  +X right  = red tint
    //  -X left   = darker
    //  +Z front  = light
    //  -Z back   = medium
    const float H = 0.42f;

    // 8 corners
    glm::vec3 corners[8] = {
        {-H,-H, H}, { H,-H, H}, { H, H, H}, {-H, H, H}, // front
        {-H,-H,-H}, { H,-H,-H}, { H, H,-H}, {-H, H,-H}, // back
    };

    // Face definitions: 4 corner indices + color
    struct Face { int i[4]; float r,g,b; };
    Face faces[6] = {
        {{3,2,6,7}, 0.82f,0.72f,0.72f}, // +X right    red tint
        {{0,1,5,4}, 0.68f,0.70f,0.74f}, // -X left     mid
        {{1,2,6,5}, 0.78f,0.82f,0.88f}, // +Z top      blue-gray (UP)
        {{3,0,4,7}, 0.52f,0.52f,0.55f}, // -Z bottom   dark
        {{0,1,2,3}, 0.72f,0.82f,0.72f}, // +Y front    green tint
        {{5,4,7,6}, 0.65f,0.67f,0.70f}, // -Y back     medium
    };

    // Build face vertices (4 verts × 6 faces, triangulated)
    std::vector<Vtx> verts;
    std::vector<uint32_t> idx;

    for(int f=0;f<6;f++){
        uint32_t base=(uint32_t)verts.size();
        for(int v=0;v<4;v++){
            auto& p=corners[faces[f].i[v]];
            verts.push_back({p.x,p.y,p.z,faces[f].r,faces[f].g,faces[f].b,1.f});
        }
        // two triangles per face
        idx.insert(idx.end(),{base,base+1,base+2, base,base+2,base+3});
    }
    m_cubeIdxCount=(int)idx.size();

    glGenVertexArrays(1,&m_cubeVAO);
    glGenBuffers(1,&m_cubeVBO);
    glGenBuffers(1,&m_cubeEBO);
    glBindVertexArray(m_cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER,m_cubeVBO);
    glBufferData(GL_ARRAY_BUFFER,verts.size()*sizeof(Vtx),verts.data(),GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m_cubeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,idx.size()*sizeof(uint32_t),idx.data(),GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vtx),(void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1,4,GL_FLOAT,GL_FALSE,sizeof(Vtx),(void*)(3*sizeof(float)));
    glBindVertexArray(0);

    // Edge lines (darker outline)
    std::vector<Vtx> ev;
    std::vector<uint32_t> eidx;
    float er=0.25f,eg=0.25f,eb=0.28f,ea=1.f;
    for(auto& p:corners)
        ev.push_back({p.x,p.y,p.z,er,eg,eb,ea});
    // 12 edges of a cube
    uint16_t edges[24]={0,1,1,2,2,3,3,0, 4,5,5,6,6,7,7,4, 0,4,1,5,2,6,3,7};
    for(int i=0;i<24;i++) eidx.push_back(edges[i]);
    m_cubeEdgeIdxCount=24;

    glGenVertexArrays(1,&m_cubeEdgeVAO);
    glGenBuffers(1,&m_cubeEdgeVBO);
    glGenBuffers(1,&m_cubeEdgeEBO);
    glBindVertexArray(m_cubeEdgeVAO);
    glBindBuffer(GL_ARRAY_BUFFER,m_cubeEdgeVBO);
    glBufferData(GL_ARRAY_BUFFER,ev.size()*sizeof(Vtx),ev.data(),GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m_cubeEdgeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,eidx.size()*sizeof(uint32_t),eidx.data(),GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vtx),(void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1,4,GL_FLOAT,GL_FALSE,sizeof(Vtx),(void*)(3*sizeof(float)));
    glBindVertexArray(0);
}

// ─────────────────────────────────────────────────────────────────────────────
void Renderer::shutdown()
{
    if(m_program)       { glDeleteProgram(m_program);               m_program=0; }
    if(m_gridVAO)       { glDeleteVertexArrays(1,&m_gridVAO);       m_gridVAO=0; }
    if(m_gridVBO)       { glDeleteBuffers(1,&m_gridVBO);            m_gridVBO=0; }
    if(m_lineVAO)       { glDeleteVertexArrays(1,&m_lineVAO);       m_lineVAO=0; }
    if(m_lineVBO)       { glDeleteBuffers(1,&m_lineVBO);            m_lineVBO=0; }
    if(m_cubeVAO)       { glDeleteVertexArrays(1,&m_cubeVAO);       m_cubeVAO=0; }
    if(m_cubeVBO)       { glDeleteBuffers(1,&m_cubeVBO);            m_cubeVBO=0; }
    if(m_cubeEBO)       { glDeleteBuffers(1,&m_cubeEBO);            m_cubeEBO=0; }
    if(m_cubeEdgeVAO)   { glDeleteVertexArrays(1,&m_cubeEdgeVAO);   m_cubeEdgeVAO=0; }
    if(m_cubeEdgeVBO)   { glDeleteBuffers(1,&m_cubeEdgeVBO);        m_cubeEdgeVBO=0; }
    if(m_cubeEdgeEBO)   { glDeleteBuffers(1,&m_cubeEdgeEBO);        m_cubeEdgeEBO=0; }
}

void Renderer::beginFrame()
{
    glViewport(0,0,m_width,m_height);
    glClearColor(0.60f,0.60f,0.60f,1.f);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
}

void Renderer::endFrame() {}

// ─────────────────────────────────────────────────────────────────────────────
void Renderer::drawGrid(const Camera& camera)
{
    if(!m_program||!m_gridVAO) return;
    glm::mat4 vp=camera.viewProjection();
    glUseProgram(m_program);
    glUniformMatrix4fv(m_vpLoc,1,GL_FALSE,glm::value_ptr(vp));
    glBindVertexArray(m_gridVAO); glDrawArrays(GL_LINES,0,m_gridVertCount);
    glBindVertexArray(m_lineVAO); glDrawArrays(GL_LINES,0,m_lineVertCount);
    glBindVertexArray(0); glUseProgram(0);
}

// ─────────────────────────────────────────────────────────────────────────────
void Renderer::drawViewCube(const Camera& camera)
{
    if(!m_program||!m_cubeVAO) return;

    const int SZ = 120;
    const int margin = 10;
    const int rightPanel = 220;
    int vpX = m_width - rightPanel - SZ - margin;
    (void)vpX; // used in label calculation below

    // ── Save full viewport state ─────────────────────────────────────────────
    GLint savedVP[4];
    glGetIntegerv(GL_VIEWPORT, savedVP);

    // ── Set cube sub-viewport ────────────────────────────────────────────────
    // Top-right corner: OpenGL Y=0 is bottom, so subtract from height
    int cubeVpY = m_height - SZ - 20 - margin; // 20 = menu bar
    glViewport(vpX, cubeVpY, SZ, SZ);

    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // ── Build rotation-only VP ───────────────────────────────────────────────
    // Strip translation — only camera rotation matters
    glm::mat4 rotView = glm::mat4(glm::mat3(camera.view()));
    glm::mat4 proj    = glm::perspective(glm::radians(40.f), 1.f, 0.1f, 10.f);
    // Pull camera back so cube fits
    glm::mat4 camBack = glm::translate(glm::mat4(1.f), glm::vec3(0,0,-2.0f));
    glm::mat4 vp      = proj * camBack * rotView;

    glUseProgram(m_program);
    glUniformMatrix4fv(m_vpLoc,1,GL_FALSE,glm::value_ptr(vp));

    // ── Draw faces ───────────────────────────────────────────────────────────
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glBindVertexArray(m_cubeVAO);
    glDrawElements(GL_TRIANGLES, m_cubeIdxCount, GL_UNSIGNED_INT, 0);

    // ── Draw edges on top ────────────────────────────────────────────────────
    glLineWidth(1.8f);
    glBindVertexArray(m_cubeEdgeVAO);
    glDrawElements(GL_LINES, m_cubeEdgeIdxCount, GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glUseProgram(0);
    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);

    // ── Compute screen-space label positions for ImGui overlay ───────────────
    // Face center directions in world space
    static const glm::vec3 faceDirs[6]={
        { 1,0,0},{-1,0,0},{0,0,1},{0,0,-1},{0,1,0},{0,-1,0}
    };
    static const char* faceNames[6]={"+X","-X","+Z","-Z","+Y","-Y"};

    for(int i=0;i<6;i++){
        glm::vec4 clip = vp * glm::vec4(faceDirs[i]*0.55f, 1.f);
        glm::vec3 ndc  = glm::vec3(clip)/clip.w;

        // Convert NDC → pixel inside our sub-viewport, then → full window
        float px = vpX + (ndc.x*0.5f+0.5f)*SZ;
        // cubeVpY in OpenGL = m_height - SZ - 20 - margin
        // In ImGui/screen Y: top of cube = 20 + margin
        float screenTop = 20.f + margin;
        float py = screenTop + (1.f-(ndc.y*0.5f+0.5f))*SZ;

        m_faceLabels[i] = { px, py, faceNames[i], ndc.z < 1.f };
    }

    // ── Restore main viewport ────────────────────────────────────────────────
    glViewport(savedVP[0],savedVP[1],savedVP[2],savedVP[3]);
    glLineWidth(1.5f);
}

void Renderer::drawScene(const Scene&,const Camera&){}
void Renderer::onResize(int w,int h){m_width=w;m_height=h;glViewport(0,0,w,h);}
void Renderer::setClearColor(const glm::vec4& c){m_clearColor=c;}
void Renderer::setGridOpacity(float t){m_gridOpacity=t;}
void Renderer::setWireframeOpacity(float t){m_wireOpacity=t;}
void Renderer::resetStats(){m_stats={};}
