#pragma once

#include <iostream>
#include <string>
#include <vector>

class Movie {
private:
    std::string movieId;
    std::string title;
    std::string genre;
    int durationMinutes;
    int ageLimit;
    double basePrice;
    double rating;

public:
    Movie();
    Movie(const std::string& movieId, const std::string& title, const std::string& genre,
          int durationMinutes, int ageLimit, double basePrice, double rating);

    // Getters
    std::string getMovieId() const;
    std::string getId() const;
    std::string getTitle() const;
    std::string getGenre() const;
    int getDurationMinutes() const;
    int getAgeLimit() const;
    double getBasePrice() const;
    double getRating() const;

    // Setters kem validate
    void setTitle(const std::string& title);
    void setGenre(const std::string& genre);
    void setDurationMinutes(int durationMinutes);
    void setAgeLimit(int ageLimit);
    void setBasePrice(double basePrice);
    void setRating(double rating);

    // Chuan hoa VD:(M001|Ten|The loai|Phut|Tuoi|Gia|Rating)
    std::string serialize() const;

    // Doc/Ghi danh sach phim ra file .txt
    static bool saveMoviesToFile(const std::string& filename, const std::vector<Movie>& movies);
    static std::vector<Movie> loadMoviesFromFile(const std::string& filename);

    // API tim kiem phim theo ID
    static Movie* findMovieById(std::vector<Movie>& movies, const std::string& movieId);
    static const Movie* findMovieById(const std::vector<Movie>& movies, const std::string& movieId);

    // Qua tai toan tu
    bool operator==(const Movie& other) const;
    bool operator<(const Movie& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Movie& movie);
    friend std::istream& operator>>(std::istream& is, Movie& movie);
};

// Ham API toan cuc 
Movie* findMovieById(std::vector<Movie>& movies, const std::string& movieId);
const Movie* findMovieById(const std::vector<Movie>& movies, const std::string& movieId);