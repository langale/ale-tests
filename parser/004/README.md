# Variable declaration parsing tests

## Single values in the right hand side

Single variable
 
- `000`: let
- `001`: const
- `002`: declare

Comma-separated list of variable

- `100`: let
- `101`: const
- `102`: declare

Variable sequence

- `200`: let
- `201`: const
- `202`: declare

Variable sequence plus comma-separated lists

- `300`: let
- `301`: const
- `302`: declare

## Multiple values in the right hand side

Comma-separated list of variables

- `400`: let
- `401`: const

Variable sequences

- `500`: let
- `501`: const

Variable sequence plus comma-separated lists

- `600`: let
- `601`: const


## Errors

- `900`: Missing variables
- `901`: Missing type
- `902`: Missing value
- `903`: Missing semicolon
