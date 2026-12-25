# Tables in the science forms: correcting a value, December 2026 (branch sci-table, from 4cf36737)

In every Chemistry, Biology and Physics form with a table, a corrected value could give a wrong answer without a word. Mean of Readings, 3 EXE 7 EXE
9 EXE, back to the 7, DEL, 8: the mean came as 5.5 from two readings (it is 6.67 from three).

| Keys | Was | Now |
|---|---|---|
| DEL on a row's only value | the row went, the next value came under the cursor and was typed over | the cell is emptied and the row stays while the cursor is on it; it closes up when the cursor leaves it, or when the form is worked out |
| DOWN, UP while typing a number, in tables and in single fields | nothing: 3 DOWN 7 DOWN 9 made 379 | ends the number and goes to the row below or above; inside a fraction or a power they still move there first |
| DOWN, UP while typing a formula | changes the last letter (Co, CO); after a digit nothing | the same after a letter; after a digit or sign it ends the formula |
| A value after the last row of a full table | went into the first field below | Execute is lit after the last row, and a further value is refused: "The table is full" |
| A row emptied with AC, EXE | stayed among the others | closes up like one emptied with DEL |

What Casio's own apps do: DOWN and UP end an entry in Statistics' lists, and here too. DEL follows Spreadsheet, which empties the cell and moves nothing;
Statistics' lists take the value out and move the rest up, which is what lost a value here. EXE goes on along the row, as before, as in Equation's
coefficients. Tables with fixed, named rows keep their way out into the fields below.

## Tests

- New: scitabletest, 1086 of 1086 (519 on 4cf36737), 25 s with 5 processes. In all forms with a table the first, a middle and the last value are put right by DEL
  and by typing over, with EXE and with DOWN; a row is cleared with DEL and with AC; the table is filled to its end and typed on; it is typed down
  its columns. 183 forms without one are filled in with DOWN. Each result is the same picture and text as the form filled in straight away.
- scitest 8433 of 8433, latetest 879 of 879; lettertest, solveidtest, nov1fix2test, homesearchtest: none worse than main. v200langtest 27 of 27 (this
  PC lacks the frames for the rest, as on main). The full list was not run, and nothing was put on a calculator.
- CGOS.g3a: 3,365,412 bytes before, 3,366,072 after (+660).
