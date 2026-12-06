#ifndef STUDENTS_UI_HPP
#define STUDENTS_UI_HPP

#include "../students_list/students_list.hpp"
#include <string>

class StudentsUI {
public:
  StudentsUI(StudentsList &list) : list_(list) {};

  void run();

private:
  StudentsList &list_;
  int current_page_index_ = 0;
  int students_per_page_ = 5;

  void render_list();
  void render_menu();
  void handle_action(int action);
  int read_id();
  std::string read_name();
  int get_max_page_index() const;
  void on_add();
  void on_add_grade();
  void on_delete();
  void on_next();
  void on_previous();
  void on_change_sort();
  void on_change_filter();
  void on_find_student();
};

#endif