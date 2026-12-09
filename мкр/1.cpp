#include <iostream>
class Human 
{
    public:
        void speak() 
        {
            std::cout << "Hello, I am a human." << std::endl;
        }
        void walk() 
        {
            std::cout << "I am walking." << std::endl;
        }
        void eat() 
        {
            std::cout << "I am eating." << std::endl;
        }
};

class Student : virtual public Human 
{
    public:
        virtual void study()
        {
            std::cout << "I am studying simple topics." << std::endl;
        }
};

class LabInstructor : virtual public Human 
{
    public:
        void checkLab() 
        {
            std::cout << "I am checking the lab." << std::endl;
        } 
};

class MastersStudent : public Student, public LabInstructor
{
    public:
        void study() override
        {
            std::cout << "I am studying advanced topics." << std::endl;
        }
};

void speakHuman(Human& human) 
{
    human.speak();
};


int main() 
{
    Human human;
    Student student;
    LabInstructor labInstructor;
    MastersStudent mastersStudent;

    std::cout << "Human Actions:" << std::endl;
    human.speak();
    human.walk();
    human.eat();

    std::cout << "\nStudent Actions:" << std::endl;
    student.speak();
    student.walk();
    student.eat();
    student.study();

    std::cout << "\nLab Instructor Actions:" << std::endl;
    labInstructor.speak();
    labInstructor.walk();
    labInstructor.eat();
    labInstructor.checkLab();

    std::cout << "\nMasters Student Actions:" << std::endl;
    mastersStudent.speak();
    mastersStudent.walk();
    mastersStudent.eat();
    mastersStudent.study();
    mastersStudent.checkLab();

    std::cout << "\n----------------" << std::endl;
    speakHuman(human);
    speakHuman(student);
    speakHuman(labInstructor);
    speakHuman(mastersStudent);
    return 0;
}