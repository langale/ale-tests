# Variable declaration parsing tests

Single variable tests
 
- `000`: let
- `001`: const
- `002`: declare

Comma-separated list of variable tests

- `100`: let
- `101`: const
- `101`: const
- `102`: declare

Variable sequence tests

- `200`: let
- `201`: const
- `202`: declare

Variable sequence plus comma-separated lists tests

- `300`: let
- `301`: const
- `302`: declare

Errors

- `900`: Missing variables
- `901`: Missing type
- `902`: Missing value
- `903`: Missing semicolon