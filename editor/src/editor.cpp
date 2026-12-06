#include <Eruptor/editor/editor.hpp>

using namespace eruptor::editor;

void eruptor::editor::Editor::Setup(const std::filesystem::path & path)
{
    engine.Init();

    resource_manager = &engine.Get_resource_manager();
    renderer = &engine.Get_renderer();
    camera = &renderer->Get_camera();

    window = &renderer->Get_window();

    auto scene_wraper = resource_manager->scene_parser.Load_scene( path );
    if(scene_wraper)
    {
        scene = scene_wraper.value();
    }
    else
    {
        scene = scene::Scene{};
    }

    app_clock;
    is_running = true;
}

void eruptor::editor::Editor::Run()
{
    while(is_running)
    {
        Update();

        Render();
    }
}

void eruptor::editor::Editor::Update()
{
    window->Update();

    std::chrono::duration<float> delta_time = app_clock.now() - last_time;

    if(window->Is_key_pressed(eruptor::event::Key::W))
    {
        camera->Process_keyboard(eruptor::renderer::Camera_movement_direction::FORWARD, delta_time.count());
    }
    if(window->Is_key_pressed(eruptor::event::Key::S))
    {
        camera->Process_keyboard(eruptor::renderer::Camera_movement_direction::BACKWARD, delta_time.count());
    }
    if(window->Is_key_pressed(eruptor::event::Key::A))
    {
        camera->Process_keyboard(eruptor::renderer::Camera_movement_direction::LEFT, delta_time.count());
    }
    if(window->Is_key_pressed(eruptor::event::Key::D))
    {
        camera->Process_keyboard(eruptor::renderer::Camera_movement_direction::RIGHT, delta_time.count());
    }

    last_time = app_clock.now();
}

void eruptor::editor::Editor::Render()
{
    renderer->Stage_scene_render_data(scene);

    renderer->Flush_render_buffor();
}

void eruptor::editor::Editor::Shutdown()
{

}

void eruptor::editor::Editor::On_event(const event::Event & event)
{
    if(event.Is<event::Event::Close_window>())
    {
        Shutdown();
        is_running = false;
    }
}
