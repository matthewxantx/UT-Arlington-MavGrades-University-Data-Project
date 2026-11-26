#include "GradesWindow.hpp"
#include "GradeLoader.hpp"

GradesWindow::GradesWindow(){
    set_title("Grades");
    set_default_size(800, 500);

    store = Gtk::ListStore::create(columns);
    table.set_model(store);
    table.append_column("Course", columns.course);
    table.append_column("Title", columns.title);
    table.append_column("Instructor", columns.instructor);
    table.append_column("Term", columns.term);
    table.append_column("GPA", columns.gpa);
    table.append_column("Drop %", columns.drop);

    open_button.set_label("Open File...");
    open_button.signal_clicked().connect(sigc::mem_fun(*this, &GradesWindow::on_open_clicked));
    file_label.set_text("No file loaded");
    file_label.set_xalign(0);
    file_label.set_hexpand(true);
    exit_button.set_label("Exit");
    exit_button.signal_clicked().connect(sigc::mem_fun(*this, &GradesWindow::on_exit_clicked));
    toolbar.set_margin(6);
    toolbar.append(open_button);
    toolbar.append(file_label);
    toolbar.append(exit_button);
    scroller.set_child(table);
    scroller.set_vexpand(true);
    root.append(toolbar);
    root.append(scroller);
    set_child(root);
}

GradesWindow::~GradesWindow(){
    delete file_dialog;
}

void GradesWindow::on_open_clicked(){
    delete file_dialog;
    file_dialog = new Gtk::FileChooserDialog("Select a datafile", Gtk::FileChooser::Action::OPEN);
    file_dialog->set_transient_for(*this);
    file_dialog->set_modal(true);
    file_dialog->add_button("_Cancel", Gtk::ResponseType::CANCEL);
    file_dialog->add_button("_Open", Gtk::ResponseType::OK);
    file_dialog->signal_response().connect(sigc::mem_fun(*this, &GradesWindow::on_file_response));
    file_dialog->show();
}

void GradesWindow::on_file_response(int response_id){
    if(response_id == static_cast<int>(Gtk::ResponseType::OK)){
        Glib::RefPtr<Gio::File> file = file_dialog->get_file();
        if(file){
            load_records(file->get_path());
        }
    }
    file_dialog->hide();
}

void GradesWindow::load_records(const std::string& filename){
    GradeLoader loader;
    std::vector<GradeRecord> records = loader.load_file(filename);
    store->clear();
    for(int i = 0; i < (int)records.size(); i++){
        Gtk::TreeModel::Row row = *(store->append());
        row[columns.course] = records[i].course;
        row[columns.title] = records[i].title;
        row[columns.instructor] = records[i].instructor;
        row[columns.term] = records[i].term;
        row[columns.gpa] = records[i].gpa_text;
        row[columns.drop] = records[i].drop_text;
    }
    file_label.set_text(filename);
}

void GradesWindow::on_exit_clicked(){
    close();
}