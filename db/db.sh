# /bin/bash

DBNAME=$1
HOST=$2
if [[ $# -ge 3 ]]; then
    PORT=$3
else
    PORT=5432
fi
if [[ $# -ge 4 ]]; then
    USER=$4
else
    USER=postgres
fi

/usr/bin/createdb --host=$HOST --port=$PORT --username=$USER --owner=$USER $DBNAME
/usr/bin/psql -f iers_db.sql --host=$HOST --port=$PORT --username=$USER $DBNAME
/usr/bin/psql -f iers_eop_c04_iau2000.sql --host=$HOST --port=$PORT --username=$USER $DBNAME
