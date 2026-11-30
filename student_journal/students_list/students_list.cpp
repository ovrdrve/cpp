#include "./students_list.hpp"
#include "../student/student.hpp"
#include <algorithm>
#include <functional>

StudentsList::StudentsList(std::vector<Student> students)
    : students_(std::move(students)) {
  StudentsList::sort_list();
}

const std::vector<Student> &StudentsList::get_list() const { return students_; }

StudentsList::SortType StudentsList::get_sort_type() const {
  return sort_type_;
}

void StudentsList::add_student(Student &student) {
  auto pos = std::lower_bound(students_.begin(), students_.end(), student,
                              StudentsList::get_sort_comparator());
  students_.insert(pos, student);
}

void StudentsList::remove_student_by_id(int target_id) {
  std::vector<Student>::iterator it = std::find_if(
      students_.begin(), students_.end(),
      [target_id](Student &student) { return target_id == student.get_id(); });

  if (it != students_.end()) {
    students_.erase(it);
  }
}

void StudentsList::set_sort_type(StudentsList::SortType sort_type) {
  sort_type_ = sort_type;
  StudentsList::sort_list();
}

std::function<bool(const Student &a, const Student &b)>
StudentsList::get_sort_comparator() {
  switch (sort_type_) {
  case StudentsList::SortType::ByName:
    return [](const Student &a, const Student &b) {
      return a.get_name() < b.get_name();
    };
  case StudentsList::SortType::ByNameReverse:
    return [](const Student &a, const Student &b) {
      return a.get_name() > b.get_name();
    };
  case StudentsList::SortType::ByAvgGrade:
    return [](const Student &a, const Student &b) {
      return a.get_average_grade() > b.get_average_grade();
    };
  }
}

void StudentsList::sort_list() {
  std::sort(students_.begin(), students_.end(), get_sort_comparator());
}