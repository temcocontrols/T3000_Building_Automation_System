-- Psychrometric charts for a T3000 panel.
-- Same records the prog file stores beside inputs, outputs and graphics screens
-- (prog version 9, Str_psychrometric_chart in T3000/CM5/ud_str.h).
--
-- Office database: host 192.168.0.3, port 5432, database t3000.
--   psql -h 192.168.0.3 -p 5432 -d t3000 -f Database/psychrometric/schema.sql
--   psql -h 192.168.0.3 -p 5432 -d t3000 -f Database/psychrometric/pending/<serial>.sql
--
-- When 192.168.0.3 does not answer, T3000 still writes the chart into the .prog
-- file and leaves a copy under Database/psychrometric/local/<serial>.psych.json
-- plus the upsert in Database/psychrometric/pending/<serial>.sql.

CREATE SCHEMA IF NOT EXISTS psychrometric;

CREATE TABLE IF NOT EXISTS psychrometric.chart (
    serial_number   integer NOT NULL,
    chart_index     smallint NOT NULL,
    used            boolean NOT NULL,
    name            varchar(21) NOT NULL,
    title           varchar(21) NOT NULL,
    unit_si         boolean NOT NULL,
    mode            smallint NOT NULL,
    edit_locked     boolean NOT NULL,
    pressure_kpa    numeric(6,2) NOT NULL,
    comfort_min_c   smallint NOT NULL,
    comfort_max_c   smallint NOT NULL,
    comfort_min_rh  smallint NOT NULL,
    comfort_max_rh  smallint NOT NULL,
    updated_at      timestamptz NOT NULL DEFAULT now(),
    PRIMARY KEY (serial_number, chart_index)
);

-- role: 0 none, 1 OA (outside air), 2 RA, 3 MA, 4 SA
-- temp_source / hum_source: 0 none, 1 manual, 2 web, 3 device (panel + point type + number)
CREATE TABLE IF NOT EXISTS psychrometric.node (
    serial_number     integer NOT NULL,
    chart_index       smallint NOT NULL,
    node_index        smallint NOT NULL,
    used              boolean NOT NULL,
    role              smallint NOT NULL,
    name              varchar(21) NOT NULL,
    temp_source       smallint NOT NULL,
    hum_source        smallint NOT NULL,
    dbt_c             numeric(6,2) NOT NULL,
    rh                numeric(5,1) NOT NULL,
    hum_ratio_g_per_kg numeric(6,2) NOT NULL,
    enthalpy_kj_per_kg numeric(6,1) NOT NULL,
    airflow           integer NOT NULL,
    color_r           smallint NOT NULL,
    color_g           smallint NOT NULL,
    color_b           smallint NOT NULL,
    node_size         smallint NOT NULL,
    show_name         boolean NOT NULL,
    temp_panel        smallint NOT NULL,
    temp_point_type   smallint NOT NULL,
    temp_point_number smallint NOT NULL,
    hum_panel         smallint NOT NULL,
    hum_point_type    smallint NOT NULL,
    hum_point_number  smallint NOT NULL,
    PRIMARY KEY (serial_number, chart_index, node_index),
    FOREIGN KEY (serial_number, chart_index)
        REFERENCES psychrometric.chart (serial_number, chart_index)
);

-- kind: 0 straight, 1 cool, 2 reheat, 3 heat, 4 mix
-- name is the label drawn on the line, for example COOL
CREATE TABLE IF NOT EXISTS psychrometric.process_line (
    serial_number   integer NOT NULL,
    chart_index     smallint NOT NULL,
    line_index      smallint NOT NULL,
    used            boolean NOT NULL,
    kind            smallint NOT NULL,
    name            varchar(21) NOT NULL,
    show_name       boolean NOT NULL,
    prev_node       smallint NOT NULL,
    next_node       smallint NOT NULL,
    thickness       smallint NOT NULL,
    color_r         smallint NOT NULL,
    color_g         smallint NOT NULL,
    color_b         smallint NOT NULL,
    PRIMARY KEY (serial_number, chart_index, line_index),
    FOREIGN KEY (serial_number, chart_index)
        REFERENCES psychrometric.chart (serial_number, chart_index)
);
