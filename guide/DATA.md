# Data analyst, charts and database connections

Ask questions of your CSVs and databases in plain language, and get answers, SQL and charts in the AI dock. The full reference is in the manual: [Data Analyst Mode](https://notepatra.org/docs.html#ai-data-analyst) and the database connection manager.

## Data Analyst mode

- Click **Data** in the AI dock header (next to Chat and Coding). The assistant becomes a data analyst: it queries attached CSVs, runs SQL on your saved database connections, and answers as Findings, Method and Suggested follow-ups.
- **CSV files**: the `csv_query` tool loads a workspace CSV into an in-memory SQLite table (up to 250,000 rows by default) and runs SQL on it, so the model computes instead of guessing. Attached CSVs get a structured digest (column types, null counts, ranges, head and tail rows).
- **Your databases**: `query_sql` runs on a saved connection. Read-only statements run at once. A structural SQL classifier sends every data change (INSERT, UPDATE, DELETE, DDL, CTE-wrapped DML, `SELECT … INTO`, stacked statements) to an **Approve / Reject card showing the exact SQL**; the model cannot approve itself, and on-disk databases open read-only at the engine level.
- A `.notepatra/data-analyst.md` file in your workspace is added as project data context.

## Charts

- **Native charts on every build and every platform**: the model writes a fenced ` ```chart ` block and Notepatra draws it with QtCharts: line, bar, pie, scatter, area, horizontal, stacked and grouped bars, donut, histogram and boxplot. Theme-aware, no browser engine.
- **Vega-Lite charts inline** (the `generate_chart` tool) in the **Full** build on Linux and Windows. On Lite, and on macOS Full (which is DuckDB-only), the spec is offered as JSON to copy instead.
- CSV data and charts read Indian digit grouping (`1,23,456`), lakh and crore with the rupee sign, and Devanagari digits as numbers.

## Database connections

- **Manage Connections…** with presets for SQL Server (ODBC, local Docker, Express named instance), Azure SQL Database, PostgreSQL, MySQL / MariaDB, SQLite and DuckDB. The form shows whether the Qt SQL driver for your choice is installed, and how to install it if not.
- **Test** opens and closes a connection without saving it. **Browse Schemas…** shows the tables and columns of a connection.
- **DuckDB** ships in the **Full** download on every platform (a `.duckdb` file, `:memory:`, or a `.csv` / `.parquet` path). The Lite download reports that DuckDB support is not compiled in.
- The **Preview pane** runs a `.sql` file as cells split by `-- %%` against a scratch database or a saved connection, read-only until you tick **Allow writes**.
- MCP clients reach the same connections through `list_connections`, `run_query`, `list_tables`, `describe_table` (read) and `execute_sql` (only after you approve it in the editor). See [MCP.md](MCP.md).

---

[Back to the README](../README.md) · [All guides](README.md) · [notepatra.org/docs](https://notepatra.org/docs.html)
