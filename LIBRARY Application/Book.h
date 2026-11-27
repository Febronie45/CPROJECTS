#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>

// The five supported book genres.
enum Genre { fiction, nonfiction, periodical, biography, children };

std::string genreToString(Genre genre);

class Book {
private:
    std::string isbn;
    std::string title;
    std::string author;
    int copyrightYear;
    bool checkedOut;
    Genre genre;
public:
    Book();
    Book(const std::string& bookIsbn, const std::string& bookTitle,
         const std::string& bookAuthor, int year, Genre bookGenre);

    std::string getISBN() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    int getCopyrightYear() const;
    bool isCheckedOut() const;
    Genre getGenre() const;

    bool checkOut();
    bool checkIn();
    bool operator==(const Book& other) const;
    bool operator!=(const Book& other) const;
    friend std::ostream& operator<<(std::ostream& output, const Book& book);
};

#endif
