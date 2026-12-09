#include "Book.h"

std::string genreToString(Genre genre) {
    switch (genre) {
        case fiction: return "Fiction";
        case nonfiction: return "Nonfiction";
        case periodical: return "Periodical";
        case biography: return "Biography";
        case children: return "Children";
        default: return "Unknown";
    }
}

Book::Book() : isbn(""), title(""), author(""), copyrightYear(0),
               checkedOut(false), genre(fiction) {}

Book::Book(const std::string& bookIsbn, const std::string& bookTitle,
           const std::string& bookAuthor, int year, Genre bookGenre)
    : isbn(bookIsbn), title(bookTitle), author(bookAuthor), copyrightYear(year),
      checkedOut(false), genre(bookGenre) {}

std::string Book::getISBN() const { return isbn; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
int Book::getCopyrightYear() const { return copyrightYear; }
bool Book::isCheckedOut() const { return checkedOut; }
Genre Book::getGenre() const { return genre; }

bool Book::checkOut() {
    if (checkedOut) return false;
    checkedOut = true;
    return true;
}

bool Book::checkIn() {
    if (!checkedOut) return false;
    checkedOut = false;
    return true;
}

bool Book::operator==(const Book& other) const { return isbn == other.isbn; }
bool Book::operator!=(const Book& other) const { return !(*this == other); }

std::ostream& operator<<(std::ostream& output, const Book& book) {
    output << "Title: " << book.title << "\n"
           << "Author: " << book.author << "\n"
           << "ISBN: " << book.isbn << "\n"
           << "Genre: " << genreToString(book.genre);
    return output;
}
