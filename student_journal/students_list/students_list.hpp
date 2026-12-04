#ifndef STUDENTS_LIST_HPP
#define STUDENTS_LIST_HPP

#include "../student/student.hpp"
#include <functional>
#include <vector>

class StudentsList {

public:
  StudentsList(std::vector<Student> students);

  enum class SortType { ByName, ByNameReverse, ByAvgGrade };

  const std::vector<Student> &get_list() const;
  StudentsList::SortType get_sort_type() const;

  void add_student(Student &student);
  void add_grade_by_id(int grade, int target_id);
  void remove_student_by_id(int target_id);
  void set_sort_type(StudentsList::SortType sort_type);

private:
  std::vector<Student> students_ = {};
  StudentsList::SortType sort_type_ = StudentsList::SortType::ByName;

  void execute_for_student(
      int id, std::function<void(std::vector<Student>::iterator)> callback);
  void sort_list();
  std::function<bool(const Student &a, const Student &b)> get_sort_comparator();
};

#endif