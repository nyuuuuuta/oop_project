#include "ConsoleRenderer.h"
#include "FileStyle.h"
#include "GameMenu.h"
#include "StandardStyle.h"
#include "InputHandler.h"

int main() {
    ConsoleRenderer renderer = ConsoleRenderer::Create<FileStyle>();
    InputHandler input;
    GameMenu menu(renderer, input);
    menu.Run();
}