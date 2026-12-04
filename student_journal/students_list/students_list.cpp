#include "./students_list.hpp"
#include "../student/student.hpp"
#include <algorithm>
#include <functional>
#include <vector>

StudentsList::StudentsList(std::vector<Student> students)
    : students_(std::move(students)) {
  sort_list();
}

const std::vector<Student> &StudentsList::get_list() const { return students_; }

StudentsList::SortType StudentsList::get_sort_type() const {
  return sort_type_;
}

void StudentsList::add_student(Student &student) {
  auto pos = std::lower_bound(students_.begin(), students_.end(), student,
                              get_sort_comparator());
  students_.insert(pos, student);
}

void StudentsList::remove_student_by_id(int target_id) {
  execute_for_student(target_id, [this](std::vector<Student>::iterator it) {
    this->students_.erase(it);
  });
}

void StudentsList::add_grade_by_id(int grade, int target_id) {
  execute_for_student(target_id, [grade](std::vector<Student>::iterator it) {
    it->add_grade(grade);
  });
}

void StudentsList::set_sort_type(StudentsList::SortType sort_type) {
  sort_type_ = sort_type;
  sort_list();
}

void StudentsList::execute_for_student(
    int id, std::function<void(std::vector<Student>::iterator)> callback) {
  std::vector<Student>::iterator it =
      std::find_if(students_.begin(), students_.end(),
                   [id](Student &student) { return id == student.get_id(); });

  if (it != students_.end()) {
    callback(it);
  }
}

std::function<bool(const Student &a, const Student &b)>
StudentsList::get_sort_comparator() {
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
}

void StudentsList::sort_list() {
  std::sort(students_.begin(), students_.end(), get_sort_comparator());
}