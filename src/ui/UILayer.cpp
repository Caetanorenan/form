#include "core/OpenGL.h"
#include "ui/UILayer.h"
#include "core/Application.h"
#include "core/Window.h"
#include "scene/Camera.h"
#include "scene/Scene.h"
#include "renderer/Renderer.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <cmath>
#include <cstring>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ─────────────────────────────────────────────────────────────────────────────
static void applyAliasTheme()
{
    ImGui::StyleColorsLight();
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 0.f; s.FrameRounding  = 0.f;
    s.ScrollbarRounding = 0.f; s.TabRounding  = 0.f;
    s.GrabRounding   = 0.f; s.WindowBorderSize = 1.f;
    s.FrameBorderSize = 0.f;
    s.ItemSpacing    = ImVec2(4.f,3.f); s.FramePadding = ImVec2(6.f,3.f);
    s.WindowPadding  = ImVec2(6.f,6.f); s.IndentSpacing = 12.f;
    s.ScrollbarSize  = 12.f;

    auto& c = s.Colors;
    ImVec4 bg0={0.82f,0.82f,0.82f,1}, bg1={0.76f,0.76f,0.76f,1};
    ImVec4 bg2={0.70f,0.70f,0.70f,1};
    ImVec4 accent={0.20f,0.47f,0.78f,1};
    ImVec4 txt={0.10f,0.10f,0.10f,1};
    ImVec4 hover={0.67f,0.67f,0.67f,1};
    ImVec4 active={0.20f,0.47f,0.78f,0.35f};

    c[ImGuiCol_WindowBg]         = bg0;
    c[ImGuiCol_ChildBg]          = bg0;
    c[ImGuiCol_PopupBg]          = ImVec4(0.86f,0.86f,0.86f,1);
    c[ImGuiCol_Border]           = bg2;
    c[ImGuiCol_Separator]        = bg2;
    c[ImGuiCol_SeparatorHovered] = accent;
    c[ImGuiCol_FrameBg]          = bg1;
    c[ImGuiCol_FrameBgHovered]   = hover;
    c[ImGuiCol_FrameBgActive]    = active;
    c[ImGuiCol_TitleBg]          = bg1;
    c[ImGuiCol_TitleBgActive]    = bg1;
    c[ImGuiCol_MenuBarBg]        = bg1;
    c[ImGuiCol_ScrollbarBg]      = bg0;
    c[ImGuiCol_ScrollbarGrab]    = bg2;
    c[ImGuiCol_CheckMark]        = accent;
    c[ImGuiCol_SliderGrab]       = accent;
    c[ImGuiCol_SliderGrabActive] = ImVec4(0.14f,0.35f,0.62f,1);
    c[ImGuiCol_Button]           = bg1;
    c[ImGuiCol_ButtonHovered]    = hover;
    c[ImGuiCol_ButtonActive]     = active;
    c[ImGuiCol_Header]           = active;
    c[ImGuiCol_HeaderHovered]    = hover;
    c[ImGuiCol_HeaderActive]     = accent;
    c[ImGuiCol_Tab]              = bg1;
    c[ImGuiCol_TabHovered]       = hover;
    c[ImGuiCol_TabActive]        = bg0;
    c[ImGuiCol_Text]             = txt;
    c[ImGuiCol_TextDisabled]     = ImVec4(0.40f,0.40f,0.40f,1);
}

// ─────────────────────────────────────────────────────────────────────────────
void UILayer::init(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    applyAliasTheme();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 410");
}

void UILayer::shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void UILayer::beginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void UILayer::endFrame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// ─────────────────────────────────────────────────────────────────────────────
// Marking Menu
// ─────────────────────────────────────────────────────────────────────────────

// 8 items arranged in a circle, starting from top going clockwise
struct MenuItem {
    const char* label;
    const char* icon;
    ImU32       color;
};

static const MenuItem k_items[8] = {
    { "Curve",    "〜", IM_COL32(200,100, 60,255) }, // N
    { "Surface",  "▭", IM_COL32( 60,160,200,255) }, // NE
    { "Point",    "✦", IM_COL32(100,180, 80,255) }, // E
    { "Trim",     "✂", IM_COL32(180, 80,180,255) }, // SE
    { "Fillet",   "⌒", IM_COL32(200,160, 60,255) }, // S
    { "Extrude",  "⬆", IM_COL32( 80,160,200,255) }, // SW
    { "Mirror",   "⇔", IM_COL32(160,100,200,255) }, // W
    { "Loft",     "⟁", IM_COL32(200, 80, 80,255) }, // NW
};

void UILayer::drawMarkingMenu()
{
    if (!m_markingMenuOpen) return;

    ImGuiIO& io  = ImGui::GetIO();
    auto*    dl  = ImGui::GetForegroundDrawList();

    const float RADIUS_INNER  = 28.f;   // dead zone
    const float RADIUS_ITEM   = 68.f;   // button center distance
    const float RADIUS_OUTER  = 108.f;  // outer edge
    const float BTN_RADIUS    = 30.f;   // button circle radius
    const int   N             = 8;
    const float ANGLE_STEP    = (float)(2.0 * M_PI / N);
    // 0 = top, clockwise
    const float ANGLE_OFFSET  = -(float)(M_PI / 2.0);

    ImVec2 origin(m_markingMenuOrigin.x, m_markingMenuOrigin.y);
    ImVec2 mouse = io.MousePos;

    // Compute vector from origin to mouse
    float dx = mouse.x - origin.x;
    float dy = mouse.y - origin.y;
    float dist = sqrtf(dx*dx + dy*dy);

    // Determine hovered item
    m_hoveredItem = -1;
    if (dist > RADIUS_INNER)
    {
        float angle = atan2f(dy, dx);
        // Normalize to [0, 2PI) starting from top, clockwise
        float norm = angle - ANGLE_OFFSET;
        while (norm < 0)           norm += (float)(2.0 * M_PI);
        while (norm >= 2.0 * M_PI) norm -= (float)(2.0 * M_PI);
        int sector = (int)(norm / ANGLE_STEP + 0.5f) % N;
        if (dist < RADIUS_OUTER)
            m_hoveredItem = sector;
    }

    // ── Background dim ──────────────────────────────────────────────────────
    dl->AddCircleFilled(origin, RADIUS_OUTER + 10.f,
        IM_COL32(30, 30, 35, 160), 64);

    // ── Segment highlights ───────────────────────────────────────────────────
    for (int i = 0; i < N; i++)
    {
        float a0 = ANGLE_OFFSET + i * ANGLE_STEP - ANGLE_STEP * 0.5f;
        float a1 = a0 + ANGLE_STEP;
        bool  hov = (i == m_hoveredItem);

        // Draw filled wedge using triangle fan
        const int SEGS = 12;
        ImVec2 fan[SEGS + 2];
        fan[0] = origin;
        for (int s = 0; s <= SEGS; s++)
        {
            float a = a0 + (a1 - a0) * s / SEGS;
            fan[s+1] = ImVec2(origin.x + cosf(a) * RADIUS_OUTER,
                              origin.y + sinf(a) * RADIUS_OUTER);
        }
        ImU32 wedgeCol = hov
            ? IM_COL32(255,255,255, 30)
            : IM_COL32(255,255,255, 8);
        for (int s = 0; s < SEGS; s++)
            dl->AddTriangleFilled(fan[0], fan[s+1], fan[s+2], wedgeCol);

        // Sector divider lines
        float ax = origin.x + cosf(a0) * RADIUS_INNER;
        float ay = origin.y + sinf(a0) * RADIUS_INNER;
        float bx = origin.x + cosf(a0) * RADIUS_OUTER;
        float by = origin.y + sinf(a0) * RADIUS_OUTER;
        dl->AddLine(ImVec2(ax,ay), ImVec2(bx,by),
            IM_COL32(255,255,255,40), 1.f);
    }

    // ── Inner circle (dead zone) ─────────────────────────────────────────────
    dl->AddCircleFilled(origin, RADIUS_INNER,
        IM_COL32(50,52,58,220), 32);
    dl->AddCircle(origin, RADIUS_INNER,
        IM_COL32(180,180,180,120), 32, 1.f);

    // ── Item buttons ────────────────────────────────────────────────────────
    for (int i = 0; i < N; i++)
    {
        float angle = ANGLE_OFFSET + i * ANGLE_STEP;
        float cx = origin.x + cosf(angle) * RADIUS_ITEM;
        float cy = origin.y + sinf(angle) * RADIUS_ITEM;
        bool  hov = (i == m_hoveredItem);

        ImU32 baseCol = k_items[i].color;
        // Dim color when not hovered
        ImU32 fillCol = hov ? baseCol : IM_COL32(
            (int)(((baseCol>>0)&0xFF)*0.55f),
            (int)(((baseCol>>8)&0xFF)*0.55f),
            (int)(((baseCol>>16)&0xFF)*0.55f), 200);

        // Button circle
        float r = hov ? BTN_RADIUS + 4.f : BTN_RADIUS;
        dl->AddCircleFilled(ImVec2(cx,cy), r, fillCol, 32);
        dl->AddCircle(ImVec2(cx,cy), r,
            hov ? IM_COL32(255,255,255,220)
                : IM_COL32(200,200,200,100), 32, hov ? 2.f : 1.f);

        // Icon (large)
        ImVec2 iconPos(cx - 7.f, cy - 16.f);
        dl->AddText(ImGui::GetFont(), 18.f, iconPos,
            IM_COL32(255,255,255,220), k_items[i].icon);

        // Label below icon
        float labelW = ImGui::CalcTextSize(k_items[i].label).x;
        ImVec2 labelPos(cx - labelW*0.5f, cy + 2.f);
        dl->AddText(labelPos,
            hov ? IM_COL32(255,255,255,255)
                : IM_COL32(220,220,220,180),
            k_items[i].label);
    }

    // ── Connector line from origin to hovered item ───────────────────────────
    if (m_hoveredItem >= 0 && dist > RADIUS_INNER)
    {
        float angle = ANGLE_OFFSET + m_hoveredItem * ANGLE_STEP;
        float tx = origin.x + cosf(angle) * (RADIUS_ITEM - BTN_RADIUS);
        float ty = origin.y + sinf(angle) * (RADIUS_ITEM - BTN_RADIUS);
        dl->AddLine(origin, ImVec2(tx,ty),
            IM_COL32(255,255,255,120), 1.5f);
    }

    // ── Outer ring ───────────────────────────────────────────────────────────
    dl->AddCircle(origin, RADIUS_OUTER + 10.f,
        IM_COL32(180,180,180,60), 64, 1.f);

    // ── Release: execute item ────────────────────────────────────────────────
    bool ctrlShift = io.KeyCtrl && io.KeyShift;
    if (!ctrlShift)
    {
        if (m_hoveredItem >= 0)
        {
            // TODO: dispatch action for k_items[m_hoveredItem].label
        }
        m_markingMenuOpen = false;
        m_hoveredItem     = -1;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
void UILayer::draw(Application& app)
{
    auto& cam = app.scene().camera();
    auto& ren = app.renderer();
    int   W   = app.window().width();
    int   H   = app.window().height();

    // ── Detect Ctrl+Shift to open marking menu ───────────────────────────────
    ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && io.KeyShift && !m_markingMenuOpen)
    {
        m_markingMenuOpen   = true;
        m_markingMenuOrigin = { io.MousePos.x, io.MousePos.y };
        m_hoveredItem       = -1;
    }

    // ── Menu bar ─────────────────────────────────────────────────────────────
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("New"))  {}
            if (ImGui::MenuItem("Open")) {}
            if (ImGui::MenuItem("Save")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Quit")) app.quit();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("View"))
        {
            if (ImGui::MenuItem("Front",     "Num1")) cam.setViewPreset("front");
            if (ImGui::MenuItem("Top",       "Num7")) cam.setViewPreset("top");
            if (ImGui::MenuItem("Side",      "Num3")) cam.setViewPreset("side");
            if (ImGui::MenuItem("Persp",     "Num5")) cam.setViewPreset("persp");
            ImGui::Separator();
            if (ImGui::MenuItem("Frame All", "F"))    cam.frameAll();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Create")) { ImGui::EndMenu(); }
        if (ImGui::BeginMenu("Edit"))   { ImGui::EndMenu(); }

        float fps = ImGui::GetIO().Framerate;
        char buf[32]; snprintf(buf, sizeof(buf), "%.0f FPS", fps);
        ImGui::SetCursorPosX(ImGui::GetContentRegionAvail().x + ImGui::GetCursorPosX() - 62.f);
        ImGui::TextDisabled("%s", buf);
        ImGui::EndMainMenuBar();
    }

    // ── Left toolbar ─────────────────────────────────────────────────────────
    const float toolW = 28.f;
    ImGui::SetNextWindowPos (ImVec2(0.f, 20.f));
    ImGui::SetNextWindowSize(ImVec2(toolW, (float)H - 44.f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(2.f,4.f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,   ImVec2(2.f,2.f));
    ImGui::Begin("##Toolbar", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove     | ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoScrollbar);

    auto toolBtn = [&](const char* label, bool active=false) -> bool {
        if (active) ImGui::PushStyleColor(ImGuiCol_Button,
            ImVec4(0.20f,0.47f,0.78f,0.4f));
        bool p = ImGui::Button(label, ImVec2(toolW-4,22));
        if (active) ImGui::PopStyleColor();
        return p;
    };
    toolBtn("↖", true);
    ImGui::Separator();
    toolBtn("✦"); toolBtn("〜"); toolBtn("▭");
    ImGui::Separator();
    toolBtn("⊕"); toolBtn("↻"); toolBtn("⤢");
    ImGui::End();
    ImGui::PopStyleVar(2);

    // ── Right panel ───────────────────────────────────────────────────────────
    const float panelW = 220.f;
    ImGui::SetNextWindowPos (ImVec2((float)W - panelW, 20.f));
    ImGui::SetNextWindowSize(ImVec2(panelW, (float)H - 44.f));
    ImGui::Begin("##Panel", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove     | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.70f,0.70f,0.70f,1.f));
    if (ImGui::CollapsingHeader("CAMERA", ImGuiTreeNodeFlags_DefaultOpen))
    {
        float fov = cam.fov();
        if (ImGui::SliderFloat("FOV", &fov, 10.f, 120.f, "%.0f°"))
            cam.setFov(fov);
        const auto& cs = cam.state();
        ImGui::Text("Dist   %.2f", cs.radius);
        ImGui::Text("Theta  %.1f°", cs.theta * 57.296f);
        ImGui::Text("Phi    %.1f°", cs.phi   * 57.296f);
    }
    ImGui::Spacing();
    if (ImGui::CollapsingHeader("DISPLAY", ImGuiTreeNodeFlags_DefaultOpen))
    {
        static float gridOp = 0.6f;
        if (ImGui::SliderFloat("Grid", &gridOp, 0.f, 1.f, "%.2f"))
            ren.setGridOpacity(gridOp);
    }
    ImGui::Spacing();
    if (ImGui::CollapsingHeader("SCENE", ImGuiTreeNodeFlags_DefaultOpen))
        ImGui::TextDisabled("No objects");
    ImGui::PopStyleColor();
    ImGui::End();

    // ── View Cube labels ──────────────────────────────────────────────────────
    ImGui::SetNextWindowPos(ImVec2(0,0));
    ImGui::SetNextWindowSize(ImVec2((float)W,(float)H));
    ImGui::SetNextWindowBgAlpha(0.f);
    ImGui::Begin("##Overlay", nullptr,
        ImGuiWindowFlags_NoTitleBar   | ImGuiWindowFlags_NoResize  |
        ImGuiWindowFlags_NoMove       | ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoInputs     | ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoDecoration);

    auto* dl = ImGui::GetWindowDrawList();
    const auto* labels = ren.faceLabels();
    ImU32 faceColors[6]={
        IM_COL32(180,60,60,220), IM_COL32(120,40,40,180),
        IM_COL32(60,120,200,220),IM_COL32(40,80,140,180),
        IM_COL32(60,160,80,220), IM_COL32(40,110,55,180),
    };
    for(int i=0;i<6;i++){
        if(!labels[i].visible) continue;
        float x=labels[i].x, y=labels[i].y;
        dl->AddCircleFilled(ImVec2(x,y),9.f,faceColors[i]);
        dl->AddText(ImVec2(x-4.f,y-7.f),IM_COL32(255,255,255,240),labels[i].text);
    }
    ImGui::End();

    // ── Status bar ────────────────────────────────────────────────────────────
    ImGui::SetNextWindowPos (ImVec2(0.f,(float)H-24.f));
    ImGui::SetNextWindowSize(ImVec2((float)W,24.f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.f,4.f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.72f,0.72f,0.72f,1.f));
    ImGui::Begin("##Status", nullptr,
        ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoScrollbar);
    ImGui::TextDisabled("READY");
    ImGui::SameLine(0,20);
    ImGui::TextDisabled("Verts: 0   Edges: 0   Faces: 0");
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();

    // ── Marking menu (drawn last = on top of everything) ─────────────────────
    drawMarkingMenu();
}
