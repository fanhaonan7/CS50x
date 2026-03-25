-- 6. Average rating of movies in 2012
SELECT AVG(rating) FROM movies JOIN ratings on movies.id = ratings.movie_id WHERE year = 2012;
