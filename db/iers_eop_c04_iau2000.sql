drop type if exists eop_set cascade;
create type eop_set as (
    id_eop bigint,
    dateutc date,
    mjd double precision,
    x_pole double precision,
    y_pole double precision,
    ut1_utc double precision,
    lod double precision,
    dx double precision,
    dy double precision,
    x_err double precision,
    y_err double precision,
    ut1_utc_err double precision,
    lod_err double precision,
    dx_err double precision,
    dy_err double precision
);

create or replace function selectEOP() returns setof eop_set as
$BODY$
declare
    r eop_set%rowtype;
begin
    for r in
        select e.id,
               e.date_utc,
               e.mjd,
               e.x_pole,
               e.y_pole,
               e.ut1_utc::DECIMAL(11, 8),
               e.lod::DECIMAL(11, 8),
               e.dX_iau2000a,
               e.dY_iau2000a,
               e.error_x_pole,
               e.error_y_pole,
               e.error_ut1_utc,
               e.error_lod,
               e.error_dX,
               e.error_dY
        from iers_eop_c04 e
            order by e.mjd asc
    loop
        return next r;
    end loop;
    return;
end
$BODY$
language 'plpgsql';

create or replace function searchEOPByDateRange(date, date) returns setof eop_set as
$BODY$
declare
    m_dateutc_from alias for $1;
    m_dateutc_to alias for $2;
    r eop_set%rowtype;
begin
    for r in
        select e.id,
               e.date_utc,
               e.mjd,
               e.x_pole,
               e.y_pole,
               e.ut1_utc::DECIMAL(11, 8),
               e.lod::DECIMAL(11, 8),
               e.dX_iau2000a,
               e.dY_iau2000a,
               e.error_x_pole,
               e.error_y_pole,
               e.error_ut1_utc,
               e.error_lod,
               e.error_dX,
               e.error_dY
        from iers_eop_c04 e
            where e.date_utc >= m_dateutc_from
                and e.date_utc <= m_dateutc_to
        order by e.mjd asc
    loop
        return next r;
    end loop;
    return;
end
$BODY$
language 'plpgsql';

create or replace function searchEOPByDate(date) returns setof eop_set as
$BODY$
declare
    m_dateutc alias for $1;
    r eop_set%rowtype;
begin
    for r in
        select e.id,
               e.date_utc,
               e.mjd,
               e.x_pole,
               e.y_pole,
               e.ut1_utc::DECIMAL(11, 8),
               e.lod::DECIMAL(11, 8),
               e.dX_iau2000a,
               e.dY_iau2000a,
               e.error_x_pole,
               e.error_y_pole,
               e.error_ut1_utc,
               e.error_lod,
               e.error_dX,
               e.error_dY
        from iers_eop_c04 e
        where e.date_utc >= m_dateutc-interval '1 day'
            and e.date_utc <= m_dateutc+interval '1 day'
        order by e.mjd asc
    loop
        return next r;
    end loop;
    return;
end
$BODY$
language 'plpgsql';

create or replace function searchEOPByMJDRange(double precision, double precision) returns setof eop_set as
$BODY$
declare
    m_mjd_from alias for $1;
    m_mjd_to alias for $2;
    r eop_set%rowtype;
begin
    for r in
        select e.id,
               e.date_utc,
               e.mjd,
               e.x_pole,
               e.y_pole,
               e.ut1_utc::DECIMAL(11, 8),
               e.lod::DECIMAL(11, 8),
               e.dX_iau2000a,
               e.dY_iau2000a,
               e.error_x_pole,
               e.error_y_pole,
               e.error_ut1_utc,
               e.error_lod,
               e.error_dX,
               e.error_dY
        from iers_eop_c04 e
            where e.mjd >= m_mjd_from
                and e.mjd <= m_mjd_to
        order by e.mjd asc
    loop
        return next r;
    end loop;
    return;
end
$BODY$
language 'plpgsql';

create or replace function searchEOPByMJD(double precision) returns setof eop_set as
$BODY$
declare
    m_mjd alias for $1;
    r eop_set%rowtype;
begin
    for r in
        select e.id,
               e.date_utc,
               e.mjd,
               e.x_pole,
               e.y_pole,
               e.ut1_utc::DECIMAL(11, 8),
               e.lod::DECIMAL(11, 8),
               e.dX_iau2000a,
               e.dY_iau2000a,
               e.error_x_pole,
               e.error_y_pole,
               e.error_ut1_utc,
               e.error_lod,
               e.error_dX,
               e.error_dY
        from iers_eop_c04 e
            where abs(e.mjd-m_mjd) <= 0.1e-15
        order by e.mjd asc
    loop
        return next r;
    end loop;
    return;
end
$BODY$
language 'plpgsql';

create or replace function insertEOP2000(date, double precision, double precision, double precision, double precision, double precision,double precision, double precision, double precision, double precision, double precision, double precision, double precision, double precision) returns bigint as
$BODY$
declare
    m_dateutc alias for $1;
    m_mjdeop alias for $2;
    m_x alias for $3;
    m_y alias for $4;
    m_ut1_utc alias for $5;
    m_lod alias for $6;
    m_dx alias for $7;
    m_dy alias for $8;
    m_x_err alias for $9;
    m_y_err alias for $10;
    m_ut1_utc_err alias for $11;
    m_lod_err alias for $12;
    m_dx_err alias for $13;
    m_dy_err alias for $14;

    id_eop bigint;
    query varchar;
    metadata_id smallint;
begin
    select into id_eop id from iers_eop_c04 e where e.mjd = m_mjdeop;
    if( id_eop is not null ) then
        select updateEOP2000(id_eop, m_dateutc, m_mjdeop, m_x, m_y, m_ut1_utc, m_lod, m_dx, m_dy, m_x_err, m_y_err,m_ut1_utc_err, m_lod_err, m_dx_err, m_dy_err);
        return id_eop;
    end if;
    select into metadata_id id from eop_metadata em where em.version = E'14 C04' and em.reference_frame = E'IAU2000A' and em.is_active;
    select into id_eop nextval('iers_eop_c04_id_seq'::regclass);
    query := E'insert into iers_eop_c04( id,
                              metadata_id,
                              date_utc,
                              mjd,
                              x_pole,
                              y_pole,
                              ut1_utc,
                              lod,
                              dX_iau2000a,
                              dY_iau2000a,
                              error_x_pole,
                              error_y_pole,
                              error_ut1_utc,
                              error_lod,
                              error_dX,
                              error_dY
                        ) values (';
    query := query || id_eop || E',' || metadata_id || E',\'' || m_dateutc || E'\'::date,' || m_mjdeop || E',' || m_x || E',' || m_y || E',' || m_ut1_utc || E',' || m_lod || E',' || m_dx || E',' || m_dy || E',' || m_x_err || E',' || m_y_err || E',' || m_ut1_utc_err || E',' || m_lod_err || E',' || m_dx_err || E',' || m_dy_err || E');';
    raise warning '%', query;
    execute query;
    return id_eop;
    exception when others then
        return -1;
end
$BODY$
language 'plpgsql';

create or replace function updateEOP2000(bigint, date, double precision, double precision, double precision, double precision, double precision,double precision, double precision, double precision, double precision, double precision, double precision, double precision, double precision) returns bigint as
$BODY$
declare
    m_id_eop alias for $1;
    m_dateutc alias for $2;
    m_mjdeop alias for $3;
    m_x alias for $4;
    m_y alias for $5;
    m_ut1_utc alias for $6;
    m_lod alias for $7;
    m_dx alias for $8;
    m_dy alias for $9;
    m_x_err alias for $10;
    m_y_err alias for $11;
    m_ut1_utc_err alias for $12;
    m_lod_err alias for $13;
    m_dx_err alias for $14;
    m_dy_err alias for $15;

    cnt integer;
begin
    select into cnt count(*) from iers_eop_c04 e where e.id = m_id_eop;
    if( cnt != 1 ) then
        raise warning 'cannot find record with id %', m_id_eop;
    end if;
    update iers_eop_c04 set date_utc = m_dateutc,
                            mjd = m_mjdeop,
                            x_pole = m_x,
                            y_pole = m_y,
                            ut1_utc = m_ut1_utc,
                            lod = m_lod,
                            dX_iau2000a = m_dx,
                            dY_iau2000a = m_dy,
                            error_x_pole = m_x_err,
                            error_y_pole = m_y_err,
                            error_ut1_utc = m_ut1_utc_err,
                            error_lod = m_lod_err,
                            error_dX = m_dx_err,
                            error_dY = m_dy_err
                        where id = m_id_eop;
    return m_id_eop;
    exception when others then
        return -1;
end
$BODY$
language 'plpgsql';

create or replace function deleteEOP2000(bigint) returns bigint as
$BODY$
declare
    id_eop alias for $1;
begin
    delete from iers_eop_c04 where id = id_eop;
    return id_eop;
    exception when others then
        return -1;
end
$BODY$
language 'plpgsql';

create or replace function updateEOPMetadata(varchar, varchar, date, text, varchar) returns smallint as
$BODY$
declare
    eop_version alias for $1;
    eop_reference alias for $2;
    eop_data_created alias for $3;
    eop_desc alias for $4;
    tname alias for $5;

    id_m smallint;
    query varchar;
begin
    select into id_m nextval('eop_metadata_id_seq'::regclass);
    insert into eop_metadata(id, version, reference_frame, data_created, description) values (id_m, eop_version, eop_reference, eop_data_created, eop_desc);
    update eop_metadata set is_active=false, updated_at=current_timestamp where id != id_m and table_name =tname;
    if( tname = E'iers_eop_c04' ) then
        update iers_eop_c04 set metadata_id=id_m;
    end if;
    return id_m;
    exception when others then
        return -1;
end
$BODY$
language 'plpgsql';
