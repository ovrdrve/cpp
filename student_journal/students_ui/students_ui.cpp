#include "./students_ui.hpp"
#include "../student/student.hpp"
#include "../students_list/students_list.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <ios>
#include <iostream>
#include <limits>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
constexpr int w_number = 3;
constexpr int w_name = 31;
constexpr int w_avr_grade = 11;
constexpr int w_bad_grades_count = 9;
constexpr int w_min_grade = 7;
constexpr int w_max_grade = 7;
constexpr int w_id = 5;

constexpr int w_total = w_number + w_name + w_avr_grade + w_bad_grades_count +
                        w_min_grade + w_max_grade + w_id + 15;

} // namespace

void StudentsUI::run() {
  while (true) {
    std::system("cls");
    render_list();
    render_menu();

    std::cout << "Enter an action (1-8): ";
    int action = 0;
    if (!(std::cin >> action) || action < 1 || action > 8) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    };

    handle_action(action);
  }
}

void StudentsUI::render_list() {
  auto print_separator = [](int width) {
    std::cout << std::string(width, '-') << '\n';
  };

  auto print_cell = [](auto align, int width, const auto &value) {
    std::cout << "| " << align << std::setw(width) << value;
  };

  // Заголовок таблицы
  print_separator(w_total);
  print_cell(std::left, w_number, "N#");
  print_cell(std::left, w_name, "Student name");
  print_cell(std::left, w_avr_grade, "Average");
  print_cell(std::left, w_bad_grades_count, "Retakes");
  print_cell(std::left, w_min_grade, "Min");
  print_cell(std::left, w_max_grade, "Max");
  print_cell(std::left, w_id, "ID");
  std::cout << "|\n";
  print_separator(w_total);

  // Таблица
  if (!list_.get_list().empty()) {
    const auto &list = list_.get_list();
    int start_i = current_page_index_ * students_per_page_;
    int end_i =
        std::min(static_cast<int>(list.size()), start_i + students_per_page_);

    for (int i = start_i; i < end_i; ++i) {
      print_cell(std::left, w_number, std::to_string(i + 1) + '.');
      print_cell(std::left, w_name, list[i].get_name());
      print_cell(std::right, w_avr_grade, list[i].get_average_grade());
      print_cell(std::right, w_bad_grades_count,
                 list[i].get_bad_grades_count());
      print_cell(std::right, w_min_grade, list[i].get_min_grade());
      print_cell(std::right, w_max_grade, list[i].get_max_grade());
      print_cell(std::left, w_id, list[i].get_id());
      std::cout << "|\n";
      print_separator(w_total);
    }
  } else {
    std::string message = "LIST IS EMPTY";
    int left_padding = w_total / 2 - message.length() / 2;
    std::cout << std::left << std::setw(w_total - 1)
              << ("|" + std::string(left_padding, ' ')) + message << "|\n";
    print_separator(w_total);
  }
}

void StudentsUI::render_menu() {
  std::string current_sort;
  std::string current_filter;

  switch (list_.get_sort_type()) {
  case StudentsList::SortType::ByName:
    current_sort = "By name";
    break;
  case StudentsList::SortType::ByNameReverse:
    current_sort = "By name(reverse)";
    break;
  case StudentsList::SortType::ByAvgGrade:
    current_sort = "By average grade";
    break;
  }

  switch (list_.get_filter_type()) {
  case StudentsList::FilterType::None:
    current_filter = "All";
    break;
  case StudentsList::FilterType::RetakesOnly:
    current_filter = "With retakes";
    break;
  case StudentsList::FilterType::WithoutRetakes:
    current_filter = "Without retakes";
    break;
  }

  std::cout << '\n'
            << "1. Add student\n"
            << "2. Add student's grade\n"
            << "3. Delete student\n\n"
            << "4. Previous page\n"
            << "5. Next page\n\n"
            << "6. Change sort [" << current_sort << "]\n"
            << "7. Change visibility [" << current_filter << "]\n\n"
            << "8. Find student\n";
}

void StudentsUI::handle_action(int action) {
  std::system("cls");
  render_list();

  switch (action) {
  case 1:
    on_add();
    break;
  case 2:
    on_add_grade();
    break;
  case 3:
    on_delete();
    break;
  case 4:
    on_previous();
    break;
  case 5:
    on_next();
    break;
  case 6:
    on_change_sort();
    break;
  case 7:
    on_change_filter();
    break;
  case 8:
    on_find_student();
  default:
    break;
  }
}

int StudentsUI::read_id() {
  std::cout << "Enter student's ID:\n";
  int id = 0;
  while (true) {
    if (!(std::cin >> id) || id < 1) {
      std::cerr << "Error: nvalid ID\n";
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    } else {
      break;
    }
  }
  return id;
}

std::string StudentsUI::read_name() {
  // очистка после предыдущего cin перед getline
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  std::cout << "Enter name:\n";
  std::string name;
  while (true) {
    std::getline(std::cin, name);
    if (!Student::is_valid_name(name)) {
      std::cerr << "Error: empty name or too long (max 30 symbols)\n";
    } else {
      break;
    }
  }
  return name;
}

int StudentsUI::get_max_page_index() const {
  int end_index = std::max(static_cast<int>(list_.get_list().size() - 1), 0);
  return end_index / students_per_page_;
}

void StudentsUI::on_add() {
  std::string name = read_name();
  std::vector<int> grades;

  while (true) {
    std::cout << "Enter grades (2-5) separated by space\n";
    std::string line;
    std::getline(std::cin, line);

    std::istringstream iss(line);
    std::string token;
    bool is_input_valid = true;

    while (iss >> token) {
      if (token.length() == 1 && Student::is_valid_grade(token[0] - '0')) {
        int grade = token[0] - '0';
        grades.push_back(grade);
      } else {
        is_input_valid = false;
        break;
      }
    }

    if (is_input_valid) {
      break;
    } else {
      std::cerr << "Error: invalid grades format\n";
      grades.clear();
    }
  }

  try {
    Student student(name, grades);
    list_.add_student(student);
  } catch (const std::exception &err) {
    std::cerr << err.what();
  }
}

void StudentsUI::on_add_grade() {
  int id = read_id();
  int grade = 0;

  std::cout << "Enter student's grade:\n";
  while (true) {
    if (!(std::cin >> grade) || !Student::is_valid_grade(grade)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    } else {
      break;
    }
  }

  list_.add_grade_by_id(grade, id);
}

void StudentsUI::on_delete() {
  int id = read_id();

  list_.remove_student_by_id(id);

  if (current_page_index_ > get_max_page_index()) {
    current_page_index_ = get_max_page_index();
  }
}

void StudentsUI::on_next() {
  if (current_page_index_ < get_max_page_index()) {
    current_page_index_++;
  }
}

void StudentsUI::on_previous() {
  if (current_page_index_ > 0) {
    current_page_index_--;
  }
}

void StudentsUI::on_change_sort() {
  StudentsList::SortType next_sort;
  switch (list_.get_sort_type()) {
  case StudentsList::SortType::ByName:
    next_sort = StudentsList::SortType::ByNameReverse;
    break;
  case StudentsList::SortType::ByNameReverse:
    next_sort = StudentsList::SortType::ByAvgGrade;
    break;
  case StudentsList::SortType::ByAvgGrade:
    next_sort = StudentsList::SortType::ByName;
    break;
  }

  list_.set_sort_type(next_sort);
}

void StudentsUI::on_change_filter() {
  StudentsList::FilterType next_filter;

  switch (list_.get_filter_type()) {
  case StudentsList::FilterType::None:
    next_filter = StudentsList::FilterType::RetakesOnly;
    break;
  case StudentsList::StudentsList::FilterType::RetakesOnly:
    next_filter = StudentsList::StudentsList::FilterType::WithoutRetakes;
    break;
  case StudentsList::StudentsList::FilterType::WithoutRetakes:
    next_filter = StudentsList::StudentsList::FilterType::None;
    break;
  }

  list_.set_filter_type(next_filter);

  if (current_page_index_ > get_max_page_index()) {
    current_page_index_ = get_max_page_index();
  }
}

void StudentsUI::on_find_student() {
  std::string target_name = read_name();
  size_t best_match_index = 0;
  bool is_match_found = false;

  for (size_t i = 0; i < list_.get_list().size(); ++i) {
    if (list_.get_list()[i].get_name() == target_name) {
      best_match_index = i;
      is_match_found = true;
      break;
    } else if (list_.get_list()[i].get_name().find(target_name) !=
                   std::string::npos &&
               !is_match_found) {
      best_match_index = i;
      is_match_found = true;
    }
  }

  if (is_match_found) {
    int target_page = best_match_index / students_per_page_;
    current_page_index_ = target_page;
  }
}