import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """Show portfolio of stocks"""
    flash("Bought!")
    # initial cash and total
    info = {"cash": 0, "total": 0}
    info["cash"] = db.execute("SELECT * FROM users WHERE id = ?", session["user_id"])[0]["cash"]
    info["total"] = info["cash"]

    # get stocks info
    stocks = db.execute(
        "SELECT symbol, SUM(shares) AS shares_sum FROM transactions WHERE user_id = ? GROUP BY symbol HAVING SUM(shares) > 0",
        session["user_id"]
    )
    for i in range(len(stocks)):
        stocks[i]["price"] = lookup(stocks[i]["symbol"])["price"]
        stocks[i]["total"] = stocks[i]["price"] * stocks[i]["shares_sum"]
        info["total"] += stocks[i]["total"]
        stocks[i]["price"] = usd(stocks[i]["price"])
        stocks[i]["total"] = usd(stocks[i]["total"])

    info["cash"] = usd(info["cash"])
    info["total"] = usd(info["total"])
    return render_template("index.html", stocks=stocks, info=info)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    # User reached route via GET (as by clicking a link)
    if request.method == "GET":
        return render_template("buy.html")
    # User reached route via POST (as by submitting a form via POST)
    else:
        symbol = request.form.get("symbol").upper()
        shares = request.form.get("shares")
        # Ensure symbol was submitted
        if not symbol:
            return apology("must provide symbol", 400)
        stock = lookup(symbol)
        # Ensure stock was correct
        if not stock:
            return apology("quote error", 400)
        # Ensure shares was a positive integer
        if not shares or not shares.isdigit() or int(shares) <= 0:
            return apology("shares must be a positive integer")
        shares = int(shares)

        user = db.execute(
            "SELECT * FROM users WHERE id = ?", session["user_id"]
        )[0]
        cost = stock["price"] * shares
        if user["cash"] >= cost:
            # update cash
            db.execute(
                "UPDATE users SET cash = cash - ? WHERE id = ?",
                cost,
                session["user_id"]
            )
            # insert into transactions
            db.execute(
                "INSERT INTO transactions (user_id, symbol, shares, price)"
                "VALUES (?, ?, ?, ?)",
                session["user_id"], symbol, shares, stock["price"]
            )
            # Redirect user to home page
            return redirect("/")

        else:
            # cannot afford the number of shares at the current price
            return apology("cannot afford it", 400)


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    # User reached route via GET (as by clicking a link)
    transactions = db.execute(
        "SELECT * FROM transactions WHERE user_id = ?",
        session["user_id"]
    )
    return render_template("history.html", transactions=transactions)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    # User reached route via GET (as by clicking a link)
    if request.method == "GET":
        return render_template("quote.html")
    # User reached route via POST (as by submitting a form via POST)
    else:
        symbol = request.form.get("symbol").upper()
        if not symbol:
            return apology("must provide symbol", 400)
        stock = lookup(symbol)
        if stock:
            return render_template("quoted.html", stock=stock)
        else:
            return apology("quote error", 400)


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    # User reached route via GET (as by clicking a link)
    if request.method == "GET":
        return render_template("register.html")
    # User reached route via POST (as by submitting a form via POST)
    else:
        username = request.form.get("username")
        password = request.form.get("password")
        confirmation = request.form.get("confirmation")

        # Ensure username was submitted
        if not username:
            return apology("must provide username", 400)

        # Ensure password was submitted
        elif not password:
            return apology("must provide password", 400)
        # Ensure confirmation was submitted
        elif not confirmation:
            return apology("must provide confirmation", 400)
        # check whether password is consistent
        elif not password == confirmation:
            return apology("password mismatch", 400)

        # save user into users
        hash = generate_password_hash(password)
        try:
            db.execute(
                "INSERT INTO users (username, hash) VALUES (?, ?)",
                username, hash
            )
        # check whether username is repeated
        except ValueError:
            return apology("repeated username", 400)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", username
        )
        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]
        # Redirect user to home page
        return redirect("/")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    # User reached route via GET (as by clicking a link)
    if request.method == "GET":
        own_stocks = db.execute(
            '''
            SELECT symbol, SUM(shares) AS shares_sum FROM transactions
            WHERE user_id = ? GROUP BY symbol HAVING SUM(shares) > 0
            ''',
            session["user_id"]
        )
        return render_template("sell.html", stocks=own_stocks)
    # User reached route via POST (as by submitting a form via POST)
    else:
        symbol = request.form.get("symbol").upper()
        shares = request.form.get("shares")
        # Ensure symbol was submitted
        if not symbol:
            return apology("must provide symbol", 400)
        stock = lookup(symbol)
        # Ensure stock was correct
        if not stock:
            return apology("quote error", 400)
        # Ensure shares was a positive integer
        if not shares or not shares.isdigit() or int(shares) <= 0:
            return apology("shares must be a positive integer")
        shares = int(shares)

        own_shares = db.execute(
            "SELECT SUM(shares) AS shares_sum FROM transactions WHERE user_id = ? AND symbol = ?;",
            session["user_id"], symbol
        )[0]["shares_sum"]
        # check whether the user own that stock
        if not own_shares or own_shares == 0:
            return apology("not own that stock", 400)

        if own_shares >= shares:
            income = stock["price"] * shares
            # update cash
            db.execute(
                "UPDATE users SET cash = cash + ? WHERE id = ?",
                income,
                session["user_id"]
            )
            # insert into transactions
            db.execute(
                "INSERT INTO transactions (user_id, symbol, shares, price)"
                "VALUES (?, ?, ?, ?)",
                session["user_id"], symbol, -shares, stock["price"]
            )
            # Redirect user to home page
            return redirect("/")

        else:
            # does not own that many shares of the stock
            return apology("no enough shares", 400)


@app.route("/password", methods=["GET", "POST"])
@login_required
def password():
    """Change password"""
    # User reached route via GET (as by clicking a link)
    if request.method == "GET":
        return render_template("password.html")
    # User reached route via POST (as by submitting a form via POST)
    else:
        old_password = request.form.get("old_password")
        new_password = request.form.get("new_password")
        confirmation = request.form.get("confirmation")
        old_hash = db.execute(
            "SELECT * FROM users WHERE id = ?", session["user_id"]
        )[0]["hash"]

        # Ensure old password was submitted
        if not old_password:
            return apology("must provide old password", 400)
        # #nsure old password was correct
        elif not check_password_hash(old_hash, old_password):
            return apology("old password was incorrect", 400)
        # Ensure new password was submitted
        elif not new_password:
            return apology("must provide new password", 400)
        # Ensure confirmation was submitted
        elif not confirmation:
            return apology("must provide confirmation", 400)
        # check whether password is consistent
        elif not new_password == confirmation:
            return apology("new password mismatch", 400)

        # save user into users
        new_hash = generate_password_hash(new_password)
        db.execute(
            "UPDATE users SET hash = ? WHERE id = ?",
            new_hash,
            session["user_id"]
        )
        # Redirect user to home page
        return redirect("/")
