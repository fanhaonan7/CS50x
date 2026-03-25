-- 11. Titles of the five highest rated movies (in order) that Chadwick Boseman starred in, starting with the highest rated
SELECT DISTINCT movies.title FROM people
JOIN stars ON people.id = stars.person_id
JOIN ratings ON stars.movie_id = ratings.movie_id
JOIN movies ON stars.movie_id = movies.id
WHERE people.name = 'Chadwick Boseman'
ORDER BY ratings.rating DESC
LIMIT 5;
