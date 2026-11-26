#include "GradeLoader.hpp"
#include "GradesWindow.hpp"
#include <gtkmm.h>

int main(int argc, char* argv[]){
    auto app = Gtk::Application::create("uta.grades.min");
    int return_code = app->make_window_and_run<GradesWindow>(argc, argv);
    return return_code;
}