create table eop_metadata(
    id smallserial not null primary key,
    version VARCHAR(20) NOT NULL DEFAULT '14 C04',
    reference_frame VARCHAR(20) NOT NULL DEFAULT 'IAU2000A',
    data_created DATE,                          -- When IERS created this series
    description TEXT,
    table_name varchar(25) not null default 'iers_eop_c04',
    -- Administrative fields
    is_active BOOLEAN DEFAULT TRUE,            -- For multiple versions
    created_at TIMESTAMPTZ DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMPTZ DEFAULT CURRENT_TIMESTAMP
);

INSERT INTO eop_metadata (id, version, reference_frame, data_created, description, table_name)
VALUES (1, '14 C04', 'IAU2000A', '2023-01-01', 'IERS EOP 14 C04 Time Series', 'iers_eop_c04');
select setval('eop_metadata_id_seq', 1, true);

create table iers_eop_c04 (
    id BIGSERIAL PRIMARY KEY,
    metadata_id SMALLINT NOT NULL REFERENCES eop_metadata(id),
    mjd DOUBLE PRECISION NOT NULL UNIQUE,           -- Modified Julian Date
    date_utc DATE NOT NULL,                         -- Date 0h UTC
    
    -- Координаты полюса (arcseconds)
    x_pole DOUBLE PRECISION NOT NULL,               -- x [arcsec]
    y_pole DOUBLE PRECISION NOT NULL,               -- y [arcsec]
    
    -- Временные параметры
    ut1_utc DOUBLE PRECISION NOT NULL,              -- UT1-UTC [seconds]
    lod DOUBLE PRECISION NOT NULL,                  -- Length of Day [ms]
    
    -- Прецессия-нутация (arcseconds)
    dX_iau2000a DOUBLE PRECISION NOT NULL,          -- dX [arcsec]
    dY_iau2000a DOUBLE PRECISION NOT NULL,          -- dY [arcsec]
    
    -- Точность и качество данных
    error_x_pole DOUBLE PRECISION,                  -- Погрешность x [arcsec]
    error_y_pole DOUBLE PRECISION,                  -- Погрешность y [arcsec]
    error_ut1_utc DOUBLE PRECISION,                 -- Погрешность UT1-UTC [sec]
    error_lod DOUBLE PRECISION,                     -- Погрешность LOD [ms]
    error_dX DOUBLE PRECISION,                      -- Погрешность dX [arcsec]
    error_dY DOUBLE PRECISION,                      -- Погрешность dY [arcsec]
    
    -- Флаги качества
    data_quality CHAR(1) DEFAULT 'P',              -- P=предварительный, F=финальный
    interpolation_flag BOOLEAN DEFAULT FALSE       -- Интерполированные данные
    
);

-- Индексы для быстрого поиска
CREATE INDEX idx_eop_mjd ON iers_eop_c04(mjd);
CREATE INDEX idx_eop_year ON iers_eop_c04(EXTRACT(YEAR FROM date_utc));
CREATE INDEX idx_eop_month ON iers_eop_c04(EXTRACT(MONTH FROM date_utc));
CREATE INDEX idx_eop_year_month ON iers_eop_c04(
    EXTRACT(YEAR FROM date_utc), 
    EXTRACT(MONTH FROM date_utc)
);
CREATE INDEX idx_eop_date ON iers_eop_c04(date_utc);


