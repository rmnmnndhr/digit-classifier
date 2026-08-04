#include "game/Canvas.hpp"
#include "core/InputManager.hpp"

char Canvas::label[8] = "";
char Canvas::modelName[32] = "";
char Canvas::datasetDir[32] = "";
int Canvas::epochs = 10;
float Canvas::learningRate= 0.85f;
float Canvas::decayRate = 0.001f;
float Canvas::momentum = 0.0001f;




Canvas::Canvas(float x, float y) {
    position = { x, y };

    // Initialize all tiles to black
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            tiles(r, c) = 0.0;
        }
    }
}

void Canvas::update(float deltatime) {

    InputManager& input = InputManager::GetInstance();

    if (input.IsMouseButtonDown(SDL_BUTTON_LEFT)) {
        int mouseX, mouseY;
        input.GetMousePosition(mouseX, mouseY);

        int centerCol = static_cast<int>((mouseX - position.x) / TILE_SIZE);
        int centerRow = static_cast<int>((mouseY - position.y) / TILE_SIZE);

        const int radius = 2;       
        const float strength = 0.05f;

        for (int r = centerRow - radius; r <= centerRow + radius; ++r) {
            for (int c = centerCol - radius; c <= centerCol + radius; ++c) {
                if (r >= 0 && r < GRID_SIZE && c >= 0 && c < GRID_SIZE) {
                    // compute distance to cursor
                    float dist = std::sqrt(float(r - centerRow) * (r - centerRow) +
                                           float(c - centerCol) * (c - centerCol));
                    

                    if (dist <= radius) {
                        // linear falloff
                        float intensity = strength * (1.0f - dist / radius);
                        tiles(r, c) = std::min(tiles(r, c) + static_cast<double>(intensity), 1.0);
                    }
                }
            }
        }
    }

    if (!ImGui::GetIO().WantCaptureKeyboard)
    {
        if (input.IsKeyPressed(SDL_SCANCODE_S)) 
        {
            if(Canvas::label[0] != '\0')
            {
                Eigen::MatrixXd flattenTile = Eigen::Map<Eigen::Matrix<double, 1, Eigen::Dynamic>>(tiles.data(), 1, tiles.size());
                this->model.saveSampleWithLabel(tiles, std::atoi(Canvas::label), 
                    std::string("assets/dataset/") + std::string(Canvas::datasetDir) + std::string(".bin"));
                tiles.setZero();
            }
            else
            {
                std::cout << "Input label" << std::endl;
            }
        }

        if (input.IsKeyPressed(SDL_SCANCODE_C)) 
        {
            tiles.setZero();
        }
    }
}

void Canvas::draw(SDL_Renderer* renderer)
{
    this->drawTiles(renderer);
    this->drawUI();
    this->drawProbabilityChart();
}

void Canvas::drawTiles(SDL_Renderer* renderer)
{
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            SDL_FRect rect{
                position.x + c * TILE_SIZE,
                position.y + r * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE
            };

            if (tiles(r, c) > 0.0) {
                SDL_SetRenderDrawColor(renderer, 255*tiles(r, c), 255*tiles(r, c), 255*tiles(r, c), 255); // white
            } else {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);       // black
            }

            SDL_RenderFillRect(renderer, &rect);
            //Grid lines
            SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
            SDL_RenderRect(renderer, &rect);

        }
    }
}


void Canvas::drawProbabilityChart()
{
    ImGuiIO& io = ImGui::GetIO();

    ImVec2 windowSize(280, 170);

    // Must match the side menu's own geometry in drawUI() so this chart sits
    // flush against its left edge.
    const float menuWidth = 300.0f;
    const float margin = 10.0f;
    float menuXPos = io.DisplaySize.x - menuWidth - margin;

    float xPos = menuXPos - margin - windowSize.x;      // directly left of the side menu
    float yPos = io.DisplaySize.y - windowSize.y - margin; // bottom of the screen

    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImVec2(xPos, yPos), ImGuiCond_Always);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar;
    ImGui::Begin("##ProbabilityChart", nullptr, flags);

    ImGui::Text("Probabilities");

    static const double digitTicks[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    static const char* digitLabels[10] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9" };

    ImPlot::PushStyleVar(ImPlotStyleVar_PlotPadding, ImVec2(0, 0));

    if (ImPlot::BeginPlot("##Probabilities", ImVec2(-1, 120)))
    {
        ImPlot::SetupAxes(nullptr, nullptr,
            ImPlotAxisFlags_NoGridLines | ImPlotAxisFlags_Lock,
            ImPlotAxisFlags_NoGridLines | ImPlotAxisFlags_Lock);

        ImPlot::SetupAxisLimits(ImAxis_X1, -0.5, 9.5, ImGuiCond_Always);
        ImPlot::SetupAxisLimits(ImAxis_Y1, 0.0, 100.0, ImGuiCond_Always);
        ImPlot::SetupAxisTicks(ImAxis_X1, digitTicks, 10, digitLabels);

        ImPlot::SetNextFillStyle(ImVec4(0.2f, 0.6f, 1.0f, 1.0f));
        ImPlot::PlotBars("##Values", this->probabilities.data(), (int)this->probabilities.size(), 0.6);

        ImPlot::EndPlot();
    }

    ImPlot::PopStyleVar();

    ImGui::End();
}

void Canvas::drawUI()
{
    ImGuiIO& io = ImGui::GetIO();

    ImVec2 windowSize(300, 780);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    float xPos = io.DisplaySize.x - windowSize.x - 10.0f;
    float yPos = 10.0f;                                   
    ImGui::SetNextWindowPos(ImVec2(xPos, yPos), ImGuiCond_Always);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar;
    
    ImGui::Begin(" ", nullptr, flags);

    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##Dataset", "Dataset", Canvas::datasetDir, IM_ARRAYSIZE(Canvas::datasetDir), ImGuiInputTextFlags_CharsNoBlank);    
    
    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##Label", "Enter label", Canvas::label, IM_ARRAYSIZE(Canvas::label), ImGuiInputTextFlags_CharsDecimal);

    if (ImGui::Button("Save", ImVec2(280, 20)))
    {
        if(Canvas::label[0] != '\0')
        {
            Eigen::MatrixXd flattenTile = Eigen::Map<Eigen::Matrix<double, 1, Eigen::Dynamic>>(tiles.data(), 1, tiles.size());
            this->model.saveSampleWithLabel(tiles, std::atoi(Canvas::label), std::string("assets/dataset/") + std::string(Canvas::datasetDir) + std::string(".bin"));
            tiles.setZero();
        }
        else
        {
            std::cout << "Input label" << std::endl;
        }

    }


    ImGui::Dummy(ImVec2(0, 40));
    ImGui::Separator();

    float windowWidth = ImGui::GetContentRegionAvail().x;
    float itemWidth = 136.0f;

    ImGui::BeginDisabled(isTraining);


    // Epochs
    ImGui::Text("Epochs");
    ImGui::SameLine();
    ImGui::SetCursorPosX(windowWidth - itemWidth);
    ImGui::SetNextItemWidth(itemWidth);
    ImGui::InputInt("##Epoch", &Canvas::epochs, 0, 0);

    // Learning Rate
    ImGui::Text("Learning Rate");
    ImGui::SameLine();
    ImGui::SetCursorPosX(windowWidth - itemWidth);
    ImGui::SetNextItemWidth(itemWidth);
    ImGui::InputFloat("##LR", &Canvas::learningRate, 0, 0, "%.3f");

    // Decay Rate
    ImGui::Text("Decay Rate");
    ImGui::SameLine();
    ImGui::SetCursorPosX(windowWidth - itemWidth);
    ImGui::SetNextItemWidth(itemWidth);
    ImGui::InputFloat("##Decay", &Canvas::decayRate, 0, 0, "%.4f");

    // Momentum
    ImGui::Text("Momentum");
    ImGui::SameLine();
    ImGui::SetCursorPosX(windowWidth - itemWidth);
    ImGui::SetNextItemWidth(itemWidth);
    ImGui::InputFloat("##Momentum", &Canvas::momentum, 0, 0, "%.4f");

    if (ImGui::Button("Train", ImVec2(280, 20)))
    {
        if (!isTraining )
        {
            isTraining = true;

            trainingThread = std::thread([this]() {
                this->model.train(Canvas::epochs, Canvas::learningRate,Canvas::decayRate, Canvas::momentum);
                isTraining = false;
            });

            trainingThread.detach();
        }

    }

    ImGui::EndDisabled();

    ImGui::Dummy(ImVec2(0, 20));


    if (!isTraining)
    {
        ImGui::Dummy(ImVec2(0, 40));
    }


    if (isTraining)
    {
        ImGui::Text("Training %d / %d epochs", model.getCurrentEpoch(), model.getTotalEpochs());
        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(0.2f, 0.6f, 1.0f, 1.0f)); // solid blue

        ImGui::ProgressBar(
            float(model.getCurrentEpoch()) / float(model.getTotalEpochs()), 
            ImVec2(280, 0)
        );

        ImGui::PopStyleColor();
    }


    ImPlot::PushStyleVar(ImPlotStyleVar_PlotPadding, ImVec2(0,0));

    if (ImPlot::BeginPlot("Loss", ImVec2(280,100)))
    {
        std::lock_guard<std::mutex> lock(model.getMetricsMutex());
        const auto& losses = model.getLosses();

        ImPlot::SetupAxes(nullptr, nullptr,
            ImPlotAxisFlags_NoDecorations | ImPlotAxisFlags_NoGridLines | ImPlotAxisFlags_Lock,
            ImPlotAxisFlags_NoDecorations | ImPlotAxisFlags_NoGridLines | ImPlotAxisFlags_Lock);

        ImPlot::SetupLegend(ImPlotLocation_North);

        if (!losses.empty())
        {
            // Match X range to data
            ImPlot::SetupAxisLimits(ImAxis_X1, 0, losses.size() - 1, ImGuiCond_Always);
            // Small headroom so a line sitting right at the edge (e.g. loss == 0)
            // isn't clipped by the zero-padding plot frame.
            ImPlot::SetupAxisLimits(ImAxis_Y1, -0.1, 3.1, ImGuiCond_Always);

            ImPlot::SetNextLineStyle(ImVec4(0.95f, 0.2f, 0.2f, 1.0f), 2.0f);
            ImPlot::PlotLine("", losses.data(), losses.size()); // EMPTY STRING, NOT nullptr
        }

        ImPlot::EndPlot();
    }

    if (ImPlot::BeginPlot("Accuracy", ImVec2(280,100)))
    {
        std::lock_guard<std::mutex> lock(model.getMetricsMutex());
        const auto& accs = model.getAccuracies();

        ImPlot::SetupAxes(nullptr, nullptr,
            ImPlotAxisFlags_NoDecorations | ImPlotAxisFlags_NoGridLines | ImPlotAxisFlags_Lock,
            ImPlotAxisFlags_NoDecorations | ImPlotAxisFlags_NoGridLines | ImPlotAxisFlags_Lock);

        ImPlot::SetupLegend(ImPlotLocation_North);

        if (!accs.empty())
        {
            ImPlot::SetupAxisLimits(ImAxis_X1, 0, accs.size() - 1, ImGuiCond_Always);
            // Small headroom so a line at/near 100% isn't pinned flush against the
            // top of the zero-padding plot frame, which made it look like the
            // graph vanished once accuracy got close to 99-100%.
            ImPlot::SetupAxisLimits(ImAxis_Y1, -3.0, 103.0, ImGuiCond_Always);

            ImPlot::SetNextLineStyle(ImVec4(0.2f, 0.9f, 0.2f, 1.0f), 2.0f);
            ImPlot::PlotLine("", accs.data(), accs.size());
        }

        ImPlot::EndPlot();
    }

    ImPlot::PopStyleVar();
    

    ImGui::Dummy(ImVec2(0, 40));
    ImGui::SetNextItemWidth(280);

    ImGui::BeginDisabled(isTraining);
    ImGui::InputTextWithHint("##ModelName", "Model Name", Canvas::modelName, IM_ARRAYSIZE(Canvas::modelName), ImGuiInputTextFlags_CharsNoBlank);
    
    
    if (ImGui::Button("Save Model", ImVec2(136, 20)))
    {
        if(Canvas::modelName[0] != '\0')
        {
            std::string path = std::string("assets/models/") + std::string(Canvas::modelName) + std::string(".bin");
            this->model.saveModel(path);
        }
        else
        {
            std::cout << "Input Model Name" << std::endl;
        }

    }
    ImGui::SameLine();

    if (ImGui::Button("Load Model", ImVec2(136, 20)))
    {
        if(modelName[0] != '\0')
        {
            std::string path = std::string("assets/models/") + std::string(modelName) + std::string(".bin");
            this->model.loadModel(path);
        }
        else
        {
            std::cout << "Input Model Name" << std::endl;
        }

    }

    

    ImGui::Dummy(ImVec2(0, 40)); // vertical spacing
    ImGui::Separator();

    
    if (ImGui::Button("Predict", ImVec2(280, 20)))
    {
        Eigen::MatrixXd flattenTile(1, 28*28);
        for(int r = 0; r < 28; ++r)
            for(int c = 0; c < 28; ++c)
                flattenTile(0, r*28 + c) = tiles(r, c);
        this->prediction = this->model.predict(flattenTile);
        this->probabilities = this->model.getProbabilities();
    }

    std::string text = "Prediction: " + std::to_string(this->prediction.first) + " Confidence: " + std::to_string(this->prediction.second);
    ImGui::SetNextItemWidth(280);
    ImGui::LabelText("##Prediction", text.c_str(), 10);

    ImGui::EndDisabled();


    float footer_height = 20.0f + ImGui::GetStyle().ItemSpacing.y;
    ImGui::SetCursorPosY(ImGui::GetWindowHeight() - footer_height - 10.0f);

    ImGui::Separator();

    if (ImGui::Button("Clear Grid", ImVec2(280, 20)))
    {
        tiles.setZero();
    }


    ImGui::End();
    
}

