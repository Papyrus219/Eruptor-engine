#ifndef ERUPTOR_EDITOR_EDITOR_HPP
#define ERUPTOR_EDITOR_EDITOR_HPP

#include <filesystem>
#include <chrono>
#include <Eruptor/eruptor.hpp>
#include <Eruptor/event/event_listener.hpp>
#include <Eruptor/event/event.hpp>
#include <Eruptor/resource/scene_parser.hpp>
#include <Eruptor/scene/scene_saver.hpp>

namespace eruptor::editor
{

class Editor: public event::Event_listener
{
public:
    void Setup(const std::filesystem::path & scene_path);
    void Run();

    virtual void On_event(const event::Event & event) override;

private:
    void Update();
    void Render();

    void Shutdown();

    Eruptor engine{};

    resource::Resource_manager * resource_manager{};
    renderer::Renderer * renderer {};
    renderer::Fly_camera * camera{};

    hardware::Window * window{};

    resource::Scene_parser * scene_parser{};
    scene::Scene_saver scene_saver{};

    scene::Scene scene{};

    std::chrono::high_resolution_clock app_clock{};
    std::chrono::high_resolution_clock::time_point last_time{};

    bool is_running{};
};

}

#endif // ERUPTOR_EDITOR_EDITOR_HPP
