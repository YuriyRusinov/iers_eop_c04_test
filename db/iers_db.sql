create table iers_eop_c04 (
    id_iers_eop_c04 bigserial not null primary key,
    date_utc date,
    mjd bigint,
    x_sec_of_arc double precision,
    y_sec_of_arc double precision,
    ut1_utc_sec double precision,
    lod_sec double precision,
    dx_sec double precision,
    dy_sec double precision,
    x_err double precision,
    y_err double precision,
    ut1_utc_err double precision,
    lod_err double precision,
    dx_sec_of_arc double precision,
    dy_sec_of_arc double precision
); 
