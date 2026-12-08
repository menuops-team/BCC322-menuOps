CREATE TABLE IF NOT EXISTS resources (
    id INTEGER PRIMARY KEY CHECK (id BETWEEN 1 AND 2147483647),
    name TEXT NOT NULL UNIQUE,
    shelf_life_days INTEGER
);

CREATE TABLE IF NOT EXISTS suppliers (
    id INTEGER PRIMARY KEY CHECK (id BETWEEN 1 AND 2147483647),
    name TEXT NOT NULL,
    cnpj TEXT NOT NULL UNIQUE,
    contact TEXT NOT NULL,
    delivery_terms TEXT NOT NULL,
    active INTEGER NOT NULL DEFAULT 1 CHECK (active IN (0, 1))
);

CREATE TABLE IF NOT EXISTS shipments (
    id INTEGER PRIMARY KEY CHECK (id BETWEEN 1 AND 2147483647),
    supplier_id INTEGER NOT NULL REFERENCES suppliers(id),
    receipt_date TEXT NOT NULL,
    accepted INTEGER NOT NULL DEFAULT 0 CHECK (accepted IN (0, 1))
);

CREATE TABLE IF NOT EXISTS shipment_items (
    shipment_id INTEGER NOT NULL REFERENCES shipments(id) ON DELETE CASCADE,
    resource_id INTEGER NOT NULL REFERENCES resources(id),
    quantity REAL NOT NULL CHECK (quantity > 0 AND quantity <= 1.7976931348623157e308),
    PRIMARY KEY (shipment_id, resource_id)
);
