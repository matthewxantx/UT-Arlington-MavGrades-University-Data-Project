#pragma once
#include "GradeRecord.hpp"
#include <gtkmm.h>
#include <vector>
#include <string>

class GradesWindow : public Gtk::Window {
public:
    GradesWindow();

    ~GradesWindow() override;

private:
    class Columns : public Gtk::TreeModel::ColumnRecord {
    public:
        Columns(){
            add(course);
            add(title);
            add(instructor);
            add(term);
            add(gpa);
            add(drop);
        }
        Gtk::TreeModelColumn<Glib::ustring> course;
        Gtk::TreeModelColumn<Glib::ustring> title;
        Gtk::TreeModelColumn<Glib::ustring> instructor;
        Gtk::TreeModelColumn<Glib::ustring> term;
        Gtk::TreeModelColumn<Glib::ustring> gpa;
        Gtk::TreeModelColumn<Glib::ustring> drop;
    };
    Columns columns;
    Glib::RefPtr<Gtk::ListStore> store;
    Gtk::ScrolledWindow scroller;
    Gtk::TreeView table;
    void on_exit_clicked();
    Gtk::Box root{Gtk::Orientation::VERTICAL, 6};
    Gtk::Button exit_button;
    void on_open_clicked();
    void on_file_response(int response_id);
    void load_records(const std::string& filename);
    Gtk::FileChooserDialog* file_dialog = nullptr;
    Gtk::Box toolbar{Gtk::Orientation::HORIZONTAL, 6};
    Gtk::Button open_button;
    Gtk::Label file_label;
};