#include "plotdata.h"
#define GL_SILENCE_DEPRECATION

#include "app.h"
#include "csvparser.h"
#include "forecast.h"
#include "futuredates.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "implot.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <memory>
#include <print>
#include <stdexcept>

namespace {

// Callback to handle GLFW errors
void glfw_error_callback(int error, const char *description) {
  std::println(stderr, "GLFW Error {}: {}", error, description);
}

} // namespace

App::App()
    :

      reader_{MENTAT_DATA_DIR, std::make_unique<CsvParser>()},
      tickers_{reader_.list_tickers()} {

  glfwSetErrorCallback(glfw_error_callback);

  // Initialize GLFW
  if (!glfwInit()) {
    throw std::runtime_error{"Failed to initialize GLFW"};
  }

  // Setup OpenGL version
#if defined(__APPLE__)
  // GL 3.2 + GLSL 150 (MacOS)
  glsl_version_ = "#version 150";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // 3.2+ only
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required on MacOS
#else
  // GL 3.0 + GLSL 130 (Windows and Linux)
  glsl_version_ = "#version 130";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#endif

  // Create window
  window_ = glfwCreateWindow(2400, 1600, "MentatCarlo", nullptr, nullptr);
  if (!window_) {
    glfwTerminate();
    throw std::runtime_error{"Failed to create window"};
  }
  glfwMakeContextCurrent(window_);
  glfwSwapInterval(1); // enable vsync

  // Setup context
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImPlot::CreateContext();

  // Setup style
  ImGui::StyleColorsDark();

  // Setup backend
  ImGui_ImplGlfw_InitForOpenGL(window_, true);
  ImGui_ImplOpenGL3_Init(glsl_version_);
}
void App::run() {

  // Main loop
  while (!glfwWindowShouldClose(window_)) {
    glfwPollEvents();

    // Start frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Prices");
    const char *preview = selected_ ? tickers_[*selected_].c_str() : "pick one";
    if (ImGui::BeginCombo("Ticker", preview)) {
      for (std::size_t i = 0; i < tickers_.size(); ++i) {
        if (ImGui::Selectable(tickers_[i].c_str(), selected_ == i)) {
          selected_ = i;

          history_ = reader_.load(tickers_[i]);
          bands_.reset();

          if (history_) {
            series_ = make_series(*history_);
          } else {
            series_ = {};
          }
        }
      }
      ImGui::EndCombo();
    }

    if (selected_ && !history_) {
      ImGui::TextUnformatted("Could not load ticker.");
    } else if (history_) {

      // look back
      ImGui::SetNextItemWidth(150);
      ImGui::InputScalar("Lookback", ImGuiDataType_U64, &forecast_.lookback);
      forecast_.lookback = std::max<std::size_t>(forecast_.lookback, 1);
      ImGui::SameLine();

      // days
      ImGui::SetNextItemWidth(150);
      ImGui::InputScalar("Days", ImGuiDataType_U64, &forecast_.days);
      forecast_.days = std::max<std::size_t>(forecast_.days, 1);
      ImGui::SameLine();

      // paths
      ImGui::SetNextItemWidth(150);
      ImGui::InputScalar("Paths", ImGuiDataType_U64, &forecast_.paths);
      forecast_.paths = std::max<std::size_t>(forecast_.paths, 1);
      ImGui::SameLine();

      ImGui::BeginDisabled(series_.x.empty());
      if (ImGui::Button("Run")) {
        bands_ = forecast(*history_, forecast_);
        if (bands_) {
          future_dates_ = future_dates(series_.x.back(), forecast_.days);
        }
      }

      ImGui::EndDisabled();

      if (ImPlot::BeginPlot("##prices", ImVec2(-1, -1))) {
        ImPlot::SetupAxisScale(ImAxis_X1, ImPlotScale_Time);
        ImPlot::PlotLine(tickers_[*selected_].c_str(), series_.x.data(),
                         series_.y.data(), static_cast<int>(series_.x.size()));

        if (bands_) {
          const int n = static_cast<int>(future_dates_.size());
          ImPlotSpec spec;
          spec.FillAlpha = 0.25f;
          ImPlot::PlotShaded("p5-p95", future_dates_.data(),
                             bands_->p5().data(), bands_->p95().data(), n,
                             spec);
          ImPlot::PlotShaded("p25-p75", future_dates_.data(),
                             bands_->p25().data(), bands_->p75().data(), n,
                             spec);
          ImPlot::PlotLine("median", future_dates_.data(), bands_->p50().data(),
                           n);
        }
        ImPlot::EndPlot();
      }
    }

    ImGui::End();

    // Render
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window_, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // Swap buffers
    glfwSwapBuffers(window_);
  }
}

App::~App() {

  // Cleanup
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImPlot::DestroyContext();
  ImGui::DestroyContext();
  glfwDestroyWindow(window_);
  glfwTerminate();
}
