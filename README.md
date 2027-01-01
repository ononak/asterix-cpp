# asterix-cpp

## Supported category messages

### CAT021 — ADS-B Target Reports (planned; not implemented)

- I021/080 — Unique 24-bit aircraft address
- I021/090 — Navigation accuracy and integrity indicators
- I021/130 — Latitude and longitude
- I021/131 — Higher-resolution latitude and longitude
- I021/160 — Ground speed and track angle
- I021/210 — ADS-B protocol version
- I021/020 — Aircraft or emitter classification

### CAT034 — Monoradar Service Messages (planned; not implemented)

- I034/000 — Message Type
- I034/010 — Data Source Identifier
- I034/020 — Sector Number
- I034/030 — Time of Day
- I034/041 — Antenna Rotation Period
- I034/050 — System Configuration and Status
- I034/060 — System Processing Mode
- I034/070 — Message Count Values
- I034/090 — Collimation Error
- I034/120 — 3D Position of Data Source

### CAT048 — Monoradar Target Reports

- I048/010 — Data Source Identifier
- I048/020 — Target Report Descriptor
- I048/030 — Warning/Error Conditions and Target Classification
- I048/040 — Measured Position in Polar Coordinates
- I048/042 — Calculated Position in Cartesian Coordinates
- I048/050 — Mode-2 Code in Octal Representation
- I048/070 — Mode-3/A Code in Octal Representation
- I048/090 — Flight Level in Binary Representation
- I048/140 — Time of Day
- I048/161 — Track Number
- I048/170 — Track Status
- I048/200 — Calculated Track Velocity in Polar Coordinates
- I048/210 — Track Quality
- I048/220 — Aircraft Address
- I048/240 — Aircraft Identification

### CAT062 — System Track Data (planned; not implemented)

- I062/010 — Data Source Identifier (SAC/SIC), FRN 1, 2 bytes
- I062/070 — Time of Track Information, FRN 4, 3 bytes
- I062/040 — Track Number, FRN 12, 2 bytes
- I062/080 — Track Status, FRN 13, variable length

### CAT063 — Sensor Status Messages (planned; not implemented)

- I063/010 — Data Source Identifier (SAC/SIC), FRN 1, 2 bytes
- I063/030 — Time of Message, FRN 3, 3 bytes
- I063/050 — Sensor Identifier (SAC/SIC), FRN 4, 2 bytes
- I063/060 — Sensor Configuration and Status, FRN 5, variable length

## License

This project is licensed under the [MIT License](LICENSE).
