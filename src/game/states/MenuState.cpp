#include "MenuState.hpp"

#include "src/engine/log/Log.hpp"
#include "src/engine/render/RenderManager.hpp"

#include <imgui.h>
#include <glad/glad.h>
#include <cmath>

void MenuState::onEnter()
{
    Log::print("start MenuState");
}

void MenuState::onExit()
{
    
}

void MenuState::update()
{
    
}

void MenuState::render(RenderManager& renderer)
{
static float bgColor[4] = { 0.15f, 0.18f, 0.22f, 1.0f };
static bool showSandboxWindow = true;
static bool showStatsWindow = true;
static bool enableVSyncSim = true;
static int worldSeed = 1337;
static float playerSpeed = 5.5f;
static float gravity = 9.81f;
static char worldName[64] = "MyFirstWorld";
static int selectedBiome = 0;
static int selectedBlock = 1;
static float blockTint[3] = { 0.4f, 0.8f, 0.2f };
static float progress = 0.0f;
static bool animateProgress = true;
static int clickCounter = 0;

// Параметры камеры для управления из UI
static glm::vec2 camPos = { 0.0f, 0.0f };
static float camZoom = 1.0f;

renderer.clear(bgColor[0], bgColor[1], bgColor[2], bgColor[3]);

// ==========================================
// ОТРИСОВКА МИРА ЧЕРЕЗ 2D-КАМЕРУ (100x100 БЛОКОВ)
// ==========================================
renderer.beginScene(m_camera);

const int cols = 100;
const int rows = 100;

const float blockSize = 16.0f;
const float gap = 1.0f;
const float step = blockSize + gap; // Ровно 1.0 единица мира на блок

const float startX = -((cols - 1) * step) * 0.5f;
const float startY = -((rows - 1) * step) * 0.5f;

for (int y = 0; y < rows; ++y)
{
    for (int x = 0; x < cols; ++x)
    {
        const glm::vec2 pos = { startX + x * step, startY + y * step };
        const glm::vec2 size = { blockSize, blockSize };

        const glm::vec4 color = {
            static_cast<float>(x) / cols,
            static_cast<float>(y) / rows,
            0.5f,
            1.0f
        };

        renderer.drawQuad(pos, size, color);
    }
}

renderer.endScene();

// ==========================================
// 1. ВЕРХНЕЕ ГЛАВНОЕ МЕНЮ (MAIN MENU BAR)
// ==========================================
if (ImGui::BeginMainMenuBar())
{
    if (ImGui::BeginMenu("Game"))
    {
        if (ImGui::MenuItem("New World", "Ctrl+N")) { Log::print("Action: New World"); }
        if (ImGui::MenuItem("Load World", "Ctrl+O")) { Log::print("Action: Load World"); }
        ImGui::Separator();
        if (ImGui::MenuItem("Exit", "Esc")) { Log::print("Action: Exit"); }
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Windows"))
    {
        ImGui::MenuItem("Widget Sandbox", nullptr, &showSandboxWindow);
        ImGui::MenuItem("Engine Stats & Camera", nullptr, &showStatsWindow);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Themes"))
    {
        if (ImGui::MenuItem("Dark Theme")) { ImGui::StyleColorsDark(); }
        if (ImGui::MenuItem("Light Theme")) { ImGui::StyleColorsLight(); }
        if (ImGui::MenuItem("Classic Theme")) { ImGui::StyleColorsClassic(); }
        ImGui::EndMenu();
    }
    ImGui::EndMainMenuBar();
}

// ==========================================
// 2. ГЛАВНОЕ МЕНЮ ИГРЫ ПО ЦЕНТРУ
// ==========================================
ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));
ImGui::SetNextWindowSize(ImVec2(320.0f, 260.0f), ImGuiCond_FirstUseEver);

if (ImGui::Begin("Blocks2d - Main Menu"))
{
    ImGui::TextColored(ImVec4(0.3f, 0.9f, 0.5f, 1.0f), "BLOCKS 2D ENGINE v0.1");
    ImGui::Separator();
    ImGui::Spacing();

    if (ImGui::Button("Play Game", ImVec2(-1.0f, 40.0f)))
    {
        Log::print("Play Game clicked!");
        ImGui::OpenPopup("StartWorldPopup");
    }

    ImGui::Spacing();

    if (ImGui::Button("Toggle Sandbox Window", ImVec2(-1.0f, 32.0f)))
    {
        showSandboxWindow = !showSandboxWindow;
    }

    if (ImGui::Button("Toggle Stats & Camera", ImVec2(-1.0f, 32.0f)))
    {
        showStatsWindow = !showStatsWindow;
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.2f, 0.2f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.3f, 0.3f, 1.0f));
    if (ImGui::Button("Quit", ImVec2(-1.0f, 32.0f)))
    {
        Log::print("Quit clicked!");
    }
    ImGui::PopStyleColor(2);

    if (ImGui::BeginPopupModal("StartWorldPopup", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("Ready to generate world '%s' with seed %d?", worldName, worldSeed);
        ImGui::Separator();
        if (ImGui::Button("Confirm", ImVec2(120, 0))) { ImGui::CloseCurrentPopup(); }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0))) { ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }
}
ImGui::End();

// ==========================================
// 3. ОКНО-ПЕСОЧНИЦА С РАЗНЫМИ ВИДЖЕТАМИ И ВКЛАДКАМИ
// ==========================================
if (showSandboxWindow)
{
    ImGui::SetNextWindowPos(ImVec2(30.0f, 50.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(430.0f, 520.0f), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Widget Sandbox", &showSandboxWindow))
    {
        if (ImGui::BeginTabBar("SandboxTabs"))
        {
            if (ImGui::BeginTabItem("World & Physics"))
            {
                ImGui::InputText("World Name", worldName, sizeof(worldName));
                ImGui::InputInt("Seed", &worldSeed);
                ImGui::SameLine();
                if (ImGui::Button("Random")) { worldSeed = (worldSeed * 1103515245 + 12345) & 0x7fffffff; }

                const char* biomes[] = { "Forest", "Desert", "Snowy Tundra", "Caves", "Volcanic" };
                ImGui::Combo("Starting Biome", &selectedBiome, biomes, IM_ARRAYSIZE(biomes));

                ImGui::SeparatorText("Physics Sliders");
                ImGui::SliderFloat("Player Speed", &playerSpeed, 1.0f, 25.0f, "%.1f m/s");
                ImGui::DragFloat("Gravity", &gravity, 0.1f, 0.0f, 30.0f, "%.2f m/s^2");

                ImGui::SeparatorText("Checkboxes & Radio Buttons");
                ImGui::Checkbox("Simulate VSync", &enableVSyncSim);
                ImGui::SameLine();
                ImGui::TextDisabled("(?)");
                if (ImGui::IsItemHovered())
                {
                    ImGui::SetTooltip("Это всплывающая подсказка (Tooltip) при наведении!");
                }

                ImGui::RadioButton("Grass Block", &selectedBlock, 0); ImGui::SameLine();
                ImGui::RadioButton("Stone Block", &selectedBlock, 1); ImGui::SameLine();
                ImGui::RadioButton("Gold Ore", &selectedBlock, 2);

                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Colors & Canvas"))
            {
                ImGui::ColorEdit4("Background Color", bgColor);
                ImGui::ColorPicker3("Block Tint", blockTint);

                ImGui::SeparatorText("Custom DrawList Preview");
                ImVec2 canvasPos = ImGui::GetCursorScreenPos();
                ImVec2 canvasSize = ImVec2(ImGui::GetContentRegionAvail().x, 120.0f);
                ImDrawList* drawList = ImGui::GetWindowDrawList();

                drawList->AddRectFilled(canvasPos, ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y), IM_COL32(30, 30, 35, 255), 6.0f);
                ImU32 blockCol = ImGui::ColorConvertFloat4ToU32(ImVec4(blockTint[0], blockTint[1], blockTint[2], 1.0f));
                drawList->AddRectFilled(
                    ImVec2(canvasPos.x + canvasSize.x * 0.5f - 35.0f, canvasPos.y + 25.0f),
                    ImVec2(canvasPos.x + canvasSize.x * 0.5f + 35.0f, canvasPos.y + 95.0f),
                    blockCol, 4.0f
                );
                drawList->AddRect(canvasPos, ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y), IM_COL32(120, 120, 140, 255), 6.0f);
                ImGui::Dummy(canvasSize);

                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Inventory Table"))
            {
                if (ImGui::TreeNode("Block Registry Tree"))
                {
                    ImGui::BulletText("ID 0: Air");
                    ImGui::BulletText("ID 1: Dirt");
                    ImGui::BulletText("ID 2: Grass");
                    ImGui::TreePop();
                }

                ImGui::Spacing();

                if (ImGui::BeginTable("BlocksTable", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
                {
                    ImGui::TableSetupColumn("ID");
                    ImGui::TableSetupColumn("Block Name");
                    ImGui::TableSetupColumn("Hardness");
                    ImGui::TableHeadersRow();

                    const char* names[] = { "Dirt", "Stone", "Iron Ore", "Diamond", "Bedrock" };
                    float hardness[] = { 0.5f, 1.5f, 3.0f, 5.0f, 999.0f };

                    for (int row = 0; row < 5; row++)
                    {
                        ImGui::TableNextRow();
                        ImGui::TableSetColumnIndex(0); ImGui::Text("#%d", row + 1);
                        ImGui::TableSetColumnIndex(1); ImGui::Text("%s", names[row]);
                        ImGui::TableSetColumnIndex(2); ImGui::Text("%.1f", hardness[row]);
                    }
                    ImGui::EndTable();
                }

                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }

        ImGui::Separator();
        if (ImGui::Button("Click Me!")) { clickCounter++; }
        ImGui::SameLine();
        ImGui::Text("Clicks: %d", clickCounter);
    }
    ImGui::End();
}

// ==========================================
// 4. ОКНО ТЕЛЕМЕТРИИ, ГРАФИКОВ И УПРАВЛЕНИЯ КАМЕРОЙ
// ==========================================
if (showStatsWindow)
{
    ImGui::SetNextWindowPos(ImVec2(820.0f, 50.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(420.0f, 440.0f), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Engine Stats & Camera", &showStatsWindow))
    {
        ImGuiIO& io = ImGui::GetIO();
        ImGui::Text("FPS: %.1f (%.3f ms/frame)", io.Framerate, 1000.0f / (io.Framerate > 0 ? io.Framerate : 1.0f));
        ImGui::Text("Mouse Pos: (%.0f, %.0f)", io.MousePos.x, io.MousePos.y);

        ImGui::SeparatorText("Camera 2D Controls");
        if (ImGui::DragFloat2("Position (X, Y)", &camPos.x, 0.25f))
        {
            m_camera.setPosition(camPos);
        }
        if (ImGui::SliderFloat("Zoom", &camZoom, 0.15f, 10.0f, "%.2fx"))
        {
            m_camera.setZoom(camZoom);
        }
        if (ImGui::Button("Reset Camera", ImVec2(-1.0f, 0.0f)))
        {
            camPos = { 0.0f, 0.0f };
            camZoom = 1.0f;
            m_camera.setPosition(camPos);
            m_camera.setZoom(camZoom);
        }

        ImGui::SeparatorText("Performance");
        static float fpsHistory[90] = { 0.0f };
        static int offset = 0;
        fpsHistory[offset] = io.Framerate;
        offset = (offset + 1) % 90;

        ImGui::PlotLines("FPS Graph", fpsHistory, 90, offset, nullptr, 0.0f, 120.0f, ImVec2(-1.0f, 65.0f));

        float wave[30];
        for (int i = 0; i < 30; i++)
        {
            wave[i] = std::sin(static_cast<float>(ImGui::GetTime()) * 3.0f + i * 0.3f);
        }
        ImGui::PlotHistogram("Noise Wave", wave, 30, 0, nullptr, -1.0f, 1.0f, ImVec2(-1.0f, 55.0f));

        ImGui::Checkbox("Animate Chunk Loading", &animateProgress);
        if (animateProgress)
        {
            progress += 0.25f * io.DeltaTime;
            if (progress > 1.0f) progress = 0.0f;
        }
        ImGui::ProgressBar(progress, ImVec2(-1.0f, 0.0f), "Generating World...");
    }
    ImGui::End();
}
}
