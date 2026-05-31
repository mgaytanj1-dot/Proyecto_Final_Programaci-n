#include "SocialNetwork.h"

#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

SocialNetwork::SocialNetwork() {

    totalStudents = 0;

    loadTimeMs = 0;
}

bool SocialNetwork::loadCSV(string filename) {

    ifstream file(filename);

    if(!file.is_open()) {

        cout << "\nError al abrir el archivo CSV.\n";

        return false;
    }

    auto start =
        chrono::high_resolution_clock::now();

    string line;

    getline(file, line);

    while(getline(file, line)) {

        stringstream ss(line);

        string studentIdStr;
        string fullName;
        string career;
        string semesterStr;
        string gpaStr;
        string skillScoreStr;

        getline(ss, studentIdStr, ',');
        getline(ss, fullName, ',');
        getline(ss, career, ',');
        getline(ss, semesterStr, ',');
        getline(ss, gpaStr, ',');
        getline(ss, skillScoreStr, ',');

        int studentId = stoi(studentIdStr);

        int semester = stoi(semesterStr);

        float gpa = stof(gpaStr);

        int skillScore = stoi(skillScoreStr);

        Student* student =
            new Student(
                studentId,
                fullName,
                career,
                semester,
                gpa,
                skillScore
            );

        hashTable.insert(student);

       avlTree.insert(student);

        totalStudents++;
    }

    auto end =
        chrono::high_resolution_clock::now();

    loadTimeMs =
        chrono::duration<double, milli>(
            end - start
        ).count();

    file.close();

    return true;
}

void SocialNetwork::showStatistics() {

    cout << "\n=========== ESTADISTICAS ===========\n";

    cout << "\nTotal estudiantes: "
         << totalStudents;

         cout << "\nTotal conexiones: "
     << graph.getTotalConnections();

     cout << "\nAltura AVL: "
     << avlTree.getTreeHeight();

    cout << "\nColisiones Hash: "
         << hashTable.getCollisions();

    cout << "\nFactor de carga: "
         << hashTable.getLoadFactor();

    cout << "\nTiempo carga CSV: "
         << loadTimeMs
         << " ms";

    cout << "\n\n====================================\n";
}

void SocialNetwork::showRanking() {

    cout << "\n=========== RANKING ACADEMICO ===========\n\n";

    avlTree.showRanking();

    cout << "\n\nAltura AVL: "
         << avlTree.getTreeHeight()
         << endl;
}

HashTable& SocialNetwork::getHashTable() {

    return hashTable;
}

Student* SocialNetwork::searchStudent(
    int studentId
) {

    return hashTable.search(
        studentId
    );
}

bool SocialNetwork::removeStudent(
    int studentId
) {

    if(
        hashTable.remove(studentId)
    ) {

        addAction(
            "Estudiante eliminado ID: "
            + to_string(studentId)
        );

        return true;
    }

    return false;
}

bool SocialNetwork::addStudent(
    Student* student
) {

    if(
        hashTable.insert(student)
    ) {

        avlTree.insert(student);

        totalStudents++;

        addAction(
    "Estudiante agregado ID: "
    + to_string(
        student->studentId
      )
);

        return true;
    }

    return false;
}

void SocialNetwork::connectStudents(
    int student1,
    int student2
) {

    graph.addConnection(
        student1,
        student2
    );

    addAction(
        "Conexion creada: "
        + to_string(student1)
        + " - "
        + to_string(student2)
    );

}

int SocialNetwork::getTotalConnections() {

    return graph.getTotalConnections();
}

void SocialNetwork::showConnections(
    int studentId
) {

    graph.showConnections(
        studentId
    );
}

void SocialNetwork::BFS(
    int studentId
) {

    graph.BFS(
        studentId
    );
}

void SocialNetwork::DFS(
    int studentId
) {

    graph.DFS(
        studentId
    );
}
bool SocialNetwork::addProjectToStudent(
    int studentId,
    Project project
) {

    Student* student =
        hashTable.search(studentId);

    if(student == nullptr) {

        return false;
    }

   if(
    student->projects.addProject(
        project
    )
) {

    addAction(
        "Proyecto agregado ID: "
        + to_string(
            project.projectId
        )
    );

    return true;
}

return false;
}

void SocialNetwork::showStudentProjects(
    int studentId
) {

    Student* student =
        hashTable.search(studentId);

    if(student == nullptr) {

        cout
            << "\nEstudiante no encontrado.\n";

        return;
    }

    student->projects.displayProjects();
}
bool SocialNetwork::areStudentsConnected(
    int student1,
    int student2
) {

    return graph.areConnected(
        student1,
        student2
    );
}

void SocialNetwork::addAction(
    string action
) {

    actionHistory.push(
        action
    );
}

void SocialNetwork::showHistory() {

    if(
        actionHistory.empty()
    ) {

        cout
            << "\nNo hay acciones registradas.\n";

        return;
    }

    stack<string> temp =
        actionHistory;

    cout
        << "\n===== HISTORIAL =====\n";

    while(
        !temp.empty()
    ) {

        cout
            << temp.top()
            << endl;

        temp.pop();
    }
}