#include <Eruptor/editor/editor.hpp>

int main(int argv, char ** argc)
{
    assert(argv > 0);
    std::filesystem::path scene_path = argc[0];

    eruptor::editor::Editor editor{};

    editor.Setup(scene_path);
    editor.Run();
}
