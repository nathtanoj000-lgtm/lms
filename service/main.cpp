#include <iostream>
#include <vector>
#include <string>
#include <sstream>

extern "C" {
#include "mongoose.h"
}

using namespace std;


// =====================================================
// USER TYPE
// =====================================================

class UserType {
protected:
    string username;
    string password;

public:
    UserType(string u = "", string p = "") {
        username = u;
        password = p;
    }

    void Login() {
        cout << "User logged in successfully.\n";
    }

    void Register() {
        cout << "User registered successfully.\n";
    }

    void Logout() {
        cout << "User logged out.\n";
    }
};


// =====================================================
// ACCOUNT
// =====================================================

class Account {
private:
    int no_borrowed_books;
    int no_reserved_books;
    int no_returned_books;
    int no_lost_books;
    double fine_amount;

public:
    Account() {
        no_borrowed_books = 0;
        no_reserved_books = 0;
        no_returned_books = 0;
        no_lost_books = 0;
        fine_amount = 0;
    }

    void borrowBook() {
        no_borrowed_books++;
    }

    bool returnBook() {
        if (no_borrowed_books > 0) {
            no_borrowed_books--;
            no_returned_books++;
            return true;
        }

        return false;
    }

    bool loseBook() {
        if (no_borrowed_books > 0) {
            no_borrowed_books--;
            no_lost_books++;
            Calculate_fine();
            return true;
        }

        return false;
    }

    void Calculate_fine() {
        fine_amount = no_lost_books * 100;
    }

    string toJSON() const {
        stringstream ss;

        ss << "{";
        ss << "\"borrowedBooks\":" << no_borrowed_books << ",";
        ss << "\"reservedBooks\":" << no_reserved_books << ",";
        ss << "\"returnedBooks\":" << no_returned_books << ",";
        ss << "\"lostBooks\":" << no_lost_books << ",";
        ss << "\"fineAmount\":" << fine_amount;
        ss << "}";

        return ss.str();
    }
};


// =====================================================
// USER
// =====================================================

class User : public UserType {
protected:
    string name;
    int id;
    Account account;

public:
    User(
        string n = "",
        int i = 0,
        string u = "",
        string p = ""
    ) : UserType(u, p) {
        name = n;
        id = i;
    }

    int getID() const {
        return id;
    }

    string getName() const {
        return name;
    }

    void Verify() {
        cout << "User verified successfully.\n";
    }

    void borrowBook() {
        account.borrowBook();
    }

    bool returnBook() {
        return account.returnBook();
    }

    bool loseBook() {
        return account.loseBook();
    }

    string getAccountJSON() const {
        return account.toJSON();
    }

    string toJSON() const {
        return "{"
               "\"id\":" + to_string(id) +
               ",\"name\":\"" + name +
               "\",\"username\":\"" + username +
               "\",\"account\":" + account.toJSON() +
               "}";
    }
};


// =====================================================
// STUDENT
// =====================================================

class Student : public User {
private:
    string studentClass;

public:
    Student(
        string n = "",
        int i = 0,
        string c = "",
        string u = "",
        string p = ""
    ) : User(n, i, u, p) {
        studentClass = c;
    }

    string toJSON() const {
        return "{"
               "\"id\":" + to_string(id) +
               ",\"name\":\"" + name +
               "\",\"username\":\"" + username +
               "\",\"class\":\"" + studentClass +
               "\",\"account\":" + account.toJSON() +
               "}";
    }
};


// =====================================================
// STAFF
// =====================================================

class Staff : public User {
private:
    string dept;

public:
    Staff(
        string n = "",
        int i = 0,
        string d = ""
    ) : User(n, i) {
        dept = d;
    }
};


// =====================================================
// LIBRARIAN
// =====================================================

class Librarian : public UserType {
private:
    string name;
    int id;

public:
    Librarian(
        string n = "",
        int i = 0
    ) {
        name = n;
        id = i;
    }

    void Verify_librarian() {
        cout << "Librarian verified successfully.\n";
    }

    string toJSON() const {
        return "{"
               "\"id\":" + to_string(id) +
               ",\"name\":\"" + name +
               "\"}";
    }
};


// =====================================================
// BOOK
// =====================================================

class Book {
private:
    string title;
    string author;
    string ISBN;
    string publication;

public:
    Book(
        string t = "",
        string a = "",
        string isbn = "",
        string pub = ""
    ) {
        title = t;
        author = a;
        ISBN = isbn;
        publication = pub;
    }

    string getTitle() const {
        return title;
    }

    string getAuthor() const {
        return author;
    }

    string getISBN() const {
        return ISBN;
    }

    string getPublication() const {
        return publication;
    }

    void setTitle(string t) {
        title = t;
    }

    void setAuthor(string a) {
        author = a;
    }

    void setPublication(string p) {
        publication = p;
    }

    string toJSON() const {
        return "{"
               "\"title\":\"" + title +
               "\",\"author\":\"" + author +
               "\",\"ISBN\":\"" + ISBN +
               "\",\"publication\":\"" + publication +
               "\"}";
    }
};


// =====================================================
// LIBRARY DATABASE
// =====================================================

class LibraryDatabase {
private:
    vector<Book> books;

public:

    void Add(Book book) {
        books.push_back(book);
        cout << "Book added successfully.\n";
    }

    bool Delete(string isbn) {

        for (auto it = books.begin();
             it != books.end();
             ++it) {

            if (it->getISBN() == isbn) {
                books.erase(it);
                return true;
            }
        }

        return false;
    }

    Book* findBook(string isbn) {

        for (Book &book : books) {

            if (book.getISBN() == isbn) {
                return &book;
            }
        }

        return nullptr;
    }

    vector<Book> getBooks() const {
        return books;
    }

    vector<Book> searchBook(string title) {

        vector<Book> result;

        for (Book &book : books) {

            if (book.getTitle() == title) {
                result.push_back(book);
            }
        }

        return result;
    }

    bool Update(
        string isbn,
        string title,
        string author,
        string publication
    ) {

        Book *book = findBook(isbn);

        if (book == nullptr) {
            return false;
        }

        book->setTitle(title);
        book->setAuthor(author);
        book->setPublication(publication);

        return true;
    }
};


// =====================================================
// GLOBAL DATA
// =====================================================

LibraryDatabase library;

vector<Student> students;


// =====================================================
// SEND JSON RESPONSE
// =====================================================

void sendJSON(
    struct mg_connection *c,
    int status,
    const string &json
) {

    mg_http_reply(
        c,
        status,
        "Content-Type: application/json\r\n",
        "%s",
        json.c_str()
    );
}


// =====================================================
// GET JSON STRING
//
// IMPORTANT:
// Your Mongoose version returns char*
// from mg_json_get_str().
// =====================================================

string getJsonString(
    struct mg_http_message *hm,
    const char *path
) {

    char *value = mg_json_get_str(
        hm->body,
        path
    );

    if (value == nullptr) {
        return "";
    }

    string result(value);

    free(value);

    return result;
}


// =====================================================
// GET ALL BOOKS
//
// GET /api/books
// =====================================================

void getAllBooks(
    struct mg_connection *c
) {

    vector<Book> books =
        library.getBooks();

    string json = "[";

    for (size_t i = 0;
         i < books.size();
         i++) {

        json += books[i].toJSON();

        if (i < books.size() - 1) {
            json += ",";
        }
    }

    json += "]";

    sendJSON(c, 200, json);
}


// =====================================================
// GET SINGLE BOOK
//
// GET /api/books/:isbn
// =====================================================

void getBook(
    struct mg_connection *c,
    string isbn
) {

    Book *book =
        library.findBook(isbn);

    if (book == nullptr) {

        sendJSON(
            c,
            404,
            "{\"message\":\"Book not found\"}"
        );

        return;
    }

    sendJSON(
        c,
        200,
        book->toJSON()
    );
}


// =====================================================
// SEARCH BOOK
//
// GET /api/books/search?title=C++
// =====================================================

void searchBook(
    struct mg_connection *c,
    struct mg_http_message *hm
) {

    char title[256];

    title[0] = '\0';

    struct mg_str queryTitle =
        mg_http_var(
            &hm->query,
            "title"
        );

    if (queryTitle.buf != nullptr) {

        size_t length =
            queryTitle.len;

        if (length >= sizeof(title)) {
            length = sizeof(title) - 1;
        }

        memcpy(
            title,
            queryTitle.buf,
            length
        );

        title[length] = '\0';
    }

    vector<Book> books =
        library.searchBook(title);

    string json = "[";

    for (size_t i = 0;
         i < books.size();
         i++) {

        json += books[i].toJSON();

        if (i < books.size() - 1) {
            json += ",";
        }
    }

    json += "]";

    sendJSON(
        c,
        200,
        json
    );
}


// =====================================================
// ADD BOOK
//
// POST /api/books
//
// Body:
//
// {
//   "title": "C++ Programming",
//   "author": "Bjarne Stroustrup",
//   "ISBN": "123",
//   "publication": "Pearson"
// }
// =====================================================

void addBook(
    struct mg_connection *c,
    struct mg_http_message *hm
) {

    string title =
        getJsonString(
            hm,
            "$.title"
        );

    string author =
        getJsonString(
            hm,
            "$.author"
        );

    string isbn =
        getJsonString(
            hm,
            "$.ISBN"
        );

    string publication =
        getJsonString(
            hm,
            "$.publication"
        );


    if (
        title.empty() ||
        author.empty() ||
        isbn.empty()
    ) {

        sendJSON(
            c,
            400,
            "{\"message\":\"Missing book information\"}"
        );

        return;
    }


    if (
        library.findBook(isbn) != nullptr
    ) {

        sendJSON(
            c,
            409,
            "{\"message\":\"ISBN already exists\"}"
        );

        return;
    }


    Book book(
        title,
        author,
        isbn,
        publication
    );

    library.Add(book);


    sendJSON(
        c,
        201,
        "{\"message\":\"Book added successfully\"}"
    );
}


// =====================================================
// UPDATE BOOK
//
// PUT /api/books/:isbn
// =====================================================

void updateBook(
    struct mg_connection *c,
    struct mg_http_message *hm,
    string isbn
) {

    string title =
        getJsonString(
            hm,
            "$.title"
        );

    string author =
        getJsonString(
            hm,
            "$.author"
        );

    string publication =
        getJsonString(
            hm,
            "$.publication"
        );


    bool success =
        library.Update(
            isbn,
            title,
            author,
            publication
        );


    if (!success) {

        sendJSON(
            c,
            404,
            "{\"message\":\"Book not found\"}"
        );

        return;
    }


    sendJSON(
        c,
        200,
        "{\"message\":\"Book updated successfully\"}"
    );
}


// =====================================================
// DELETE BOOK
//
// DELETE /api/books/:isbn
// =====================================================

void deleteBook(
    struct mg_connection *c,
    string isbn
) {

    bool success =
        library.Delete(isbn);


    if (!success) {

        sendJSON(
            c,
            404,
            "{\"message\":\"Book not found\"}"
        );

        return;
    }


    sendJSON(
        c,
        200,
        "{\"message\":\"Book deleted successfully\"}"
    );
}


// =====================================================
// CREATE STUDENT
//
// POST /api/users
// =====================================================

void createStudent(
    struct mg_connection *c,
    struct mg_http_message *hm
) {

    string name =
        getJsonString(
            hm,
            "$.name"
        );

    string studentClass =
        getJsonString(
            hm,
            "$.class"
        );

    string username =
        getJsonString(
            hm,
            "$.username"
        );

    string password =
        getJsonString(
            hm,
            "$.password"
        );


    double idValue =
        mg_json_get_num(
            hm->body,
            "$.id"
        );

    int id =
        static_cast<int>(
            idValue
        );


    if (
        name.empty() ||
        username.empty() ||
        password.empty()
    ) {

        sendJSON(
            c,
            400,
            "{\"message\":\"Missing student information\"}"
        );

        return;
    }


    Student student(
        name,
        id,
        studentClass,
        username,
        password
    );


    students.push_back(student);


    sendJSON(
        c,
        201,
        "{\"message\":\"Student registered successfully\"}"
    );
}


// =====================================================
// GET STUDENT ACCOUNT
//
// GET /api/users/:id/account
// =====================================================

void getAccount(
    struct mg_connection *c,
    int id
) {

    for (Student &student : students) {

        if (student.getID() == id) {

            string json =
                "{"
                "\"id\":" +
                to_string(id) +
                ",\"account\":" +
                student.getAccountJSON() +
                "}";

            sendJSON(
                c,
                200,
                json
            );

            return;
        }
    }


    sendJSON(
        c,
        404,
        "{\"message\":\"Student not found\"}"
    );
}


// =====================================================
// BORROW BOOK
//
// POST /api/users/:id/borrow/:isbn
// =====================================================

void borrowBook(
    struct mg_connection *c,
    int id,
    string isbn
) {

    Book *book =
        library.findBook(isbn);


    if (book == nullptr) {

        sendJSON(
            c,
            404,
            "{\"message\":\"Book not found\"}"
        );

        return;
    }


    for (Student &student : students) {

        if (student.getID() == id) {

            student.borrowBook();

            sendJSON(
                c,
                200,
                "{\"message\":\"Book borrowed successfully\"}"
            );

            return;
        }
    }


    sendJSON(
        c,
        404,
        "{\"message\":\"Student not found\"}"
    );
}


// =====================================================
// RETURN BOOK
//
// POST /api/users/:id/return/:isbn
// =====================================================

void returnBook(
    struct mg_connection *c,
    int id,
    string isbn
) {

    Book *book =
        library.findBook(isbn);


    if (book == nullptr) {

        sendJSON(
            c,
            404,
            "{\"message\":\"Book not found\"}"
        );

        return;
    }


    for (Student &student : students) {

        if (student.getID() == id) {

            if (student.returnBook()) {

                sendJSON(
                    c,
                    200,
                    "{\"message\":\"Book returned successfully\"}"
                );

            } else {

                sendJSON(
                    c,
                    400,
                    "{\"message\":\"No borrowed books\"}"
                );
            }

            return;
        }
    }


    sendJSON(
        c,
        404,
        "{\"message\":\"Student not found\"}"
    );
}


// =====================================================
// LOSE BOOK
//
// POST /api/users/:id/lose/:isbn
// =====================================================

void loseBook(
    struct mg_connection *c,
    int id,
    string isbn
) {

    Book *book =
        library.findBook(isbn);


    if (book == nullptr) {

        sendJSON(
            c,
            404,
            "{\"message\":\"Book not found\"}"
        );

        return;
    }


    for (Student &student : students) {

        if (student.getID() == id) {

            if (student.loseBook()) {

                sendJSON(
                    c,
                    200,
                    "{"
                    "\"message\":\"Book marked as lost\","
                    "\"fine\":100"
                    "}"
                );

            } else {

                sendJSON(
                    c,
                    400,
                    "{\"message\":\"No borrowed books\"}"
                );
            }

            return;
        }
    }


    sendJSON(
        c,
        404,
        "{\"message\":\"Student not found\"}"
    );
}


// =====================================================
// HTTP EVENT HANDLER
// =====================================================

static void ev_handler(
    struct mg_connection *c,
    int ev,
    void *ev_data
) {

    if (ev != MG_EV_HTTP_MSG) {
        return;
    }


    struct mg_http_message *hm =
        (struct mg_http_message *) ev_data;


    // =================================================
    // ROOT
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("GET"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/"),
            nullptr
        )
    ) {

        sendJSON(
            c,
            200,
            "{"
            "\"message\":\"Library Management API is running\","
            "\"version\":\"1.0\""
            "}"
        );

        return;
    }


    // =================================================
    // GET ALL BOOKS
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("GET"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/books"),
            nullptr
        )
    ) {

        getAllBooks(c);

        return;
    }


    // =================================================
    // SEARCH BOOK
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("GET"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/books/search"),
            nullptr
        )
    ) {

        searchBook(
            c,
            hm
        );

        return;
    }


    // =================================================
    // GET BOOK BY ISBN
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("GET"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/books/#"),
            nullptr
        )
    ) {

        string uri(
            hm->uri.buf,
            hm->uri.len
        );

        string isbn =
            uri.substr(
                string("/api/books/").length()
            );


        getBook(
            c,
            isbn
        );

        return;
    }


    // =================================================
    // ADD BOOK
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("POST"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/books"),
            nullptr
        )
    ) {

        addBook(
            c,
            hm
        );

        return;
    }


    // =================================================
    // UPDATE BOOK
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("PUT"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/books/#"),
            nullptr
        )
    ) {

        string uri(
            hm->uri.buf,
            hm->uri.len
        );

        string isbn =
            uri.substr(
                string("/api/books/").length()
            );


        updateBook(
            c,
            hm,
            isbn
        );

        return;
    }


    // =================================================
    // DELETE BOOK
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("DELETE"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/books/#"),
            nullptr
        )
    ) {

        string uri(
            hm->uri.buf,
            hm->uri.len
        );

        string isbn =
            uri.substr(
                string("/api/books/").length()
            );


        deleteBook(
            c,
            isbn
        );

        return;
    }


    // =================================================
    // CREATE STUDENT
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("POST"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/users"),
            nullptr
        )
    ) {

        createStudent(
            c,
            hm
        );

        return;
    }


    // =================================================
    // GET ACCOUNT
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("GET"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/users/#/account"),
            nullptr
        )
    ) {

        string uri(
            hm->uri.buf,
            hm->uri.len
        );

        string part =
            uri.substr(
                string("/api/users/").length()
            );

        size_t position =
            part.find("/account");


        if (position != string::npos) {

            int id =
                stoi(
                    part.substr(
                        0,
                        position
                    )
                );


            getAccount(
                c,
                id
            );

            return;
        }
    }


    // =================================================
    // BORROW BOOK
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("POST"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/users/#/borrow/#"),
            nullptr
        )
    ) {

        string uri(
            hm->uri.buf,
            hm->uri.len
        );

        string part =
            uri.substr(
                string("/api/users/").length()
            );

        size_t position =
            part.find("/borrow/");


        if (position != string::npos) {

            int id =
                stoi(
                    part.substr(
                        0,
                        position
                    )
                );

            string isbn =
                part.substr(
                    position + 8
                );


            borrowBook(
                c,
                id,
                isbn
            );

            return;
        }
    }


    // =================================================
    // RETURN BOOK
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("POST"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/users/#/return/#"),
            nullptr
        )
    ) {

        string uri(
            hm->uri.buf,
            hm->uri.len
        );

        string part =
            uri.substr(
                string("/api/users/").length()
            );

        size_t position =
            part.find("/return/");


        if (position != string::npos) {

            int id =
                stoi(
                    part.substr(
                        0,
                        position
                    )
                );

            string isbn =
                part.substr(
                    position + 8
                );


            returnBook(
                c,
                id,
                isbn
            );

            return;
        }
    }


    // =================================================
    // LOSE BOOK
    // =================================================

    if (
        mg_match(
            hm->method,
            mg_str("POST"),
            nullptr
        ) &&
        mg_match(
            hm->uri,
            mg_str("/api/users/#/lose/#"),
            nullptr
        )
    ) {

        string uri(
            hm->uri.buf,
            hm->uri.len
        );

        string part =
            uri.substr(
                string("/api/users/").length()
            );

        size_t position =
            part.find("/lose/");


        if (position != string::npos) {

            int id =
                stoi(
                    part.substr(
                        0,
                        position
                    )
                );

            string isbn =
                part.substr(
                    position + 6
                );


            loseBook(
                c,
                id,
                isbn
            );

            return;
        }
    }


    // =================================================
    // 404
    // =================================================

    sendJSON(
        c,
        404,
        "{\"message\":\"API endpoint not found\"}"
    );
}


// =====================================================
// MAIN
// =====================================================

int main() {

    struct mg_mgr mgr;


    // Initialize Mongoose

    mg_mgr_init(
        &mgr
    );


    // Start server

    struct mg_connection *connection =
        mg_http_listen(
            &mgr,
            "http://0.0.0.0:8000",
            ev_handler,
            nullptr
        );


    if (connection == nullptr) {

        cerr <<
            "Failed to start server."
            << endl;

        mg_mgr_free(
            &mgr
        );

        return 1;
    }


    cout << endl;

    cout <<
        "======================================"
        << endl;

    cout <<
        "     LIBRARY MANAGEMENT API"
        << endl;

    cout <<
        "======================================"
        << endl;

    cout <<
        "Server running at:"
        << endl;

    cout <<
        "http://localhost:8000"
        << endl;

    cout << endl;

    cout <<
        "BOOK API"
        << endl;

    cout <<
        "GET    /api/books"
        << endl;

    cout <<
        "GET    /api/books/:isbn"
        << endl;

    cout <<
        "GET    /api/books/search?title=..."
        << endl;

    cout <<
        "POST   /api/books"
        << endl;

    cout <<
        "PUT    /api/books/:isbn"
        << endl;

    cout <<
        "DELETE /api/books/:isbn"
        << endl;

    cout << endl;

    cout <<
        "USER API"
        << endl;

    cout <<
        "POST   /api/users"
        << endl;

    cout <<
        "GET    /api/users/:id/account"
        << endl;

    cout <<
        "POST   /api/users/:id/borrow/:isbn"
        << endl;

    cout <<
        "POST   /api/users/:id/return/:isbn"
        << endl;

    cout <<
        "POST   /api/users/:id/lose/:isbn"
        << endl;

    cout << endl;


    // =================================================
    // SERVER LOOP
    // =================================================

    while (true) {

        mg_mgr_poll(
            &mgr,
            1000
        );
    }


    mg_mgr_free(
        &mgr
    );

    return 0;
}