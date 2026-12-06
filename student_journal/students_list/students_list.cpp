#include "./students_list.hpp"
#include "../student/student.hpp"
#include <algorithm>
#include <functional>
#include <stdexcept>
#include <vector>

StudentsList::StudentsList(std::vector<Student> students)
    : students_(std::move(students)) {
  sort_list();
}

const std::vector<Student> &StudentsList::get_list() const {
  if (filter_type_ == FilterType::None) {
    return students_;
  } else {
    return filtered_students_cache_;
  }
}

StudentsList::SortType StudentsList::get_sort_type() const {
  return sort_type_;
}

StudentsList::FilterType StudentsList::get_filter_type() const {
  return filter_type_;
}

void StudentsList::add_student(Student &student) {
  auto pos = std::lower_bound(students_.begin(), students_.end(), student,
                              get_sort_comparator());
  students_.insert(pos, student);

  update_filter_cache();
}

void StudentsList::remove_student_by_id(int target_id) {
  bool is_found =
      execute_for_student(target_id, [this](std::vector<Student>::iterator it) {
        this->students_.erase(it);
      });

  if (is_found) {
    update_filter_cache();
  }
}

void StudentsList::add_grade_by_id(int grade, int target_id) {
  bool is_found = execute_for_student(
      target_id,
      [grade](std::vector<Student>::iterator it) { it->add_grade(grade); });

  if (is_found) {
    sort_list();
    update_filter_cache();
  }
}

void StudentsList::set_sort_type(StudentsList::SortType sort_type) {
  sort_type_ = sort_type;
  sort_list();
  update_filter_cache();
}

void StudentsList::set_filter_type(StudentsList::FilterType filter_type) {
  filter_type_ = filter_type;
  update_filter_cache();
}

bool StudentsList::execute_for_student(
    int id, std::function<void(std::vector<Student>::iterator)> callback) {
  std::vector<Student>::iterator it =
      std::find_if(students_.begin(), students_.end(),
                   [id](Student &student) { return id == student.get_id(); });

  if (it != students_.end()) {
    callback(it);
    return true;
  } else {
    return false;
  }
}

std::function<bool(const Student &a, const Student &b)>
StudentsList::get_sort_comparator() const {
  switch (sort_type_) {
  case SortType::ByName:
    return [](const Student &a, const Student &b) {
      return a.get_name() < b.get_name();
    };
  case SortType::ByNameReverse:
    return [](const Student &a, const Student &b) {
      return a.get_name() > b.get_name();
    };
  case SortType::ByAvgGrade:
    return [](const Student &a, const Student &b) {
      return a.get_average_grade() > b.get_average_grade();
    };
  }

  throw std::logic_error("Invalid sort type");
}

void StudentsList::sort_list() {
  std::sort(students_.begin(), students_.end(), get_sort_comparator());
}

void StudentsList::update_filter_cache() {
  filtered_students_cache_.clear();

  switch (filter_type_) {
  case FilterType::None:
    break;
  case FilterType::RetakesOnly:
    for (const auto &student : students_) {
      if (student.get_bad_grades_count() > 0) {
        filtered_students_cache_.push_back(student);
      }
    }
    break;
  case FilterType::WithoutRetakes:
    for (const auto &student : students_) {
      if (student.get_bad_grades_count() == 0) {
        filtered_students_cache_.push_back(student);
      }
    }
    break;
  }
};