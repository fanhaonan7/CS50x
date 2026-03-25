-- Keep a log of any SQL queries you execute as you solve the mystery.
-- 查看当天犯罪记录报告
SELECT license_plate FROM crime_scene_reports
WHERE year = 2025 AND month = 7 AND day = 28 AND street = 'Humphrey Street';

-- 查看案发当天的采访记录
SELECT name, transcript FROM interviews
WHERE year = 2025 AND month = 7 AND day = 28;

-- 查看案发当天在Leggett Street的ATM取钱的账户所属人id
SELECT person_id FROM bank_accounts
WHERE account_number IN (
    SELECT account_number FROM atm_transactions
    WHERE year = 2025 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw'
);


-- 查面包店 10:15–10:25 离开的车
SELECT license_plate FROM bakery_security_logs
WHERE year = 2025 AND month = 7 AND day = 28 AND hour = 10 AND minute BETWEEN 15 AND 25 AND activity = 'exit';

-- 查当天通话时间 < 60 秒的电话
SELECT caller, receiver FROM phone_calls
WHERE year = 2025 AND month = 7 AND day = 28 AND duration < 60;

-- 查第二天（7 月 29 日）从 Fiftyville 起飞的最早航班
SELECT id FROM flights
WHERE origin_airport_id = (
    SELECT id
    FROM airports
    WHERE city = 'Fiftyville'
)
AND year = 2025 AND month = 7 AND day = 29 ORDER BY hour, minute LIMIT 1;

-- 查看该航班的所有乘客
SELECT passport_number
FROM passengers
WHERE flight_id = (
    SELECT id
    FROM flights
    WHERE origin_airport_id = (
        SELECT id FROM airports WHERE city = 'Fiftyville'
    )
    AND year = 2025 AND month = 7 AND day = 29
    ORDER BY hour, minute LIMIT 1
);

-- 小偷
SELECT name FROM people
WHERE id IN (
    SELECT person_id FROM bank_accounts
    WHERE account_number IN (
        SELECT account_number FROM atm_transactions
        WHERE year = 2025 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw'
    )
)
AND license_plate IN (
    SELECT license_plate FROM bakery_security_logs
    WHERE year = 2025 AND month = 7 AND day = 28 AND hour = 10 AND minute BETWEEN 15 AND 25 AND activity = 'exit'
)
AND phone_number IN (
    SELECT caller FROM phone_calls
    WHERE year = 2025 AND month = 7 AND day = 28 AND duration < 60
)
AND passport_number IN (
    SELECT passport_number
    FROM passengers
    WHERE flight_id = (
        SELECT id
        FROM flights
        WHERE origin_airport_id = (
            SELECT id FROM airports WHERE city = 'Fiftyville'
        )
        AND year = 2025 AND month = 7 AND day = 29
        ORDER BY hour, minute LIMIT 1
    )
);

-- 同伙：查 Bruce 打给了谁
SELECT name FROM people
WHERE phone_number = (
    SELECT receiver FROM phone_calls
    WHERE caller = (
        SELECT phone_number FROM people WHERE name = 'Bruce'
    )
    AND year = 2025 AND month = 7 AND day = 28 AND duration < 60
);

-- 查逃跑目的地城市
SELECT city FROM airports
WHERE id = (
    SELECT destination_airport_id FROM flights
    WHERE origin_airport_id = (
        SELECT id FROM airports WHERE city = 'Fiftyville'
    )
    AND year = 2025 AND month = 7 AND day = 29
    ORDER BY hour, minute LIMIT 1
);

