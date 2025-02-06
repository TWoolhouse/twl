#define tw_cf_log(lvl, err) tw_expr({ _tw_cf_log_at(lvl, err, tw_location); })

#define tw_cf_log_at(lvl, err, loc) tw_expr({ _tw_cf_log_at(lvl, err, loc); })

#define tw_cf_log_why(lvl, err, fmt, ...) tw_expr({ _tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); })

#define tw_cf_log_at_why(lvl, err, loc, fmt, ...) tw_expr({ _tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__); })

#define tw_cf_if_log(cond, lvl, err)              \
	tw_expr({                                     \
		if (cond) {                               \
			_tw_cf_log_at(lvl, err, tw_location); \
		}                                         \
	})

#define tw_cf_if_log_at(cond, lvl, err, loc) \
	tw_expr({                                \
		if (cond) {                          \
			_tw_cf_log_at(lvl, err, loc);    \
		}                                    \
	})

#define tw_cf_if_log_why(cond, lvl, err, fmt, ...)                        \
	tw_expr({                                                             \
		if (cond) {                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_if_log_at_why(cond, lvl, err, loc, fmt, ...)        \
	tw_expr({                                                     \
		if (cond) {                                               \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__); \
		}                                                         \
	})

#define tw_cf_if_then_log(cond, then, lvl, err)   \
	tw_expr({                                     \
		if (cond) {                               \
			{                                     \
				then;                             \
			}                                     \
			_tw_cf_log_at(lvl, err, tw_location); \
		}                                         \
	})

#define tw_cf_if_then_log_at(cond, then, lvl, err, loc) \
	tw_expr({                                           \
		if (cond) {                                     \
			{                                           \
				then;                                   \
			}                                           \
			_tw_cf_log_at(lvl, err, loc);               \
		}                                               \
	})

#define tw_cf_if_then_log_why(cond, then, lvl, err, fmt, ...)             \
	tw_expr({                                                             \
		if (cond) {                                                       \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_if_then_log_at_why(cond, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                         \
		if (cond) {                                                   \
			{                                                         \
				then;                                                 \
			}                                                         \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);     \
		}                                                             \
	})

#define tw_cf_if_null_log(ptr, lvl, err)          \
	tw_expr({                                     \
		if (tw_unlikely((ptr) == NULL)) {         \
			_tw_cf_log_at(lvl, err, tw_location); \
		}                                         \
	})

#define tw_cf_if_null_log_at(ptr, lvl, err, loc) \
	tw_expr({                                    \
		if (tw_unlikely((ptr) == NULL)) {        \
			_tw_cf_log_at(lvl, err, loc);        \
		}                                        \
	})

#define tw_cf_if_null_log_why(ptr, lvl, err, fmt, ...)                    \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_if_null_log_at_why(ptr, lvl, err, loc, fmt, ...)    \
	tw_expr({                                                     \
		if (tw_unlikely((ptr) == NULL)) {                         \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__); \
		}                                                         \
	})

#define tw_cf_if_null_then_log(ptr, then, lvl, err) \
	tw_expr({                                       \
		if (tw_unlikely((ptr) == NULL)) {           \
			{                                       \
				then;                               \
			}                                       \
			_tw_cf_log_at(lvl, err, tw_location);   \
		}                                           \
	})

#define tw_cf_if_null_then_log_at(ptr, then, lvl, err, loc) \
	tw_expr({                                               \
		if (tw_unlikely((ptr) == NULL)) {                   \
			{                                               \
				then;                                       \
			}                                               \
			_tw_cf_log_at(lvl, err, loc);                   \
		}                                                   \
	})

#define tw_cf_if_null_then_log_why(ptr, then, lvl, err, fmt, ...)         \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_if_null_then_log_at_why(ptr, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);         \
		}                                                                 \
	})

#define tw_cf_if_err_log(err, lvl)                \
	tw_expr({                                     \
		if (tw_unlikely((err) != tw_ok)) {        \
			_tw_cf_log_at(lvl, err, tw_location); \
		}                                         \
	})

#define tw_cf_if_err_log_at(err, lvl, loc) \
	tw_expr({                              \
		if (tw_unlikely((err) != tw_ok)) { \
			_tw_cf_log_at(lvl, err, loc);  \
		}                                  \
	})

#define tw_cf_if_err_log_why(err, lvl, fmt, ...)                          \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_if_err_log_at_why(err, lvl, loc, fmt, ...)          \
	tw_expr({                                                     \
		if (tw_unlikely((err) != tw_ok)) {                        \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__); \
		}                                                         \
	})

#define tw_cf_if_err_then_log(err, then, lvl)     \
	tw_expr({                                     \
		if (tw_unlikely((err) != tw_ok)) {        \
			{                                     \
				then;                             \
			}                                     \
			_tw_cf_log_at(lvl, err, tw_location); \
		}                                         \
	})

#define tw_cf_if_err_then_log_at(err, then, lvl, loc) \
	tw_expr({                                         \
		if (tw_unlikely((err) != tw_ok)) {            \
			{                                         \
				then;                                 \
			}                                         \
			_tw_cf_log_at(lvl, err, loc);             \
		}                                             \
	})

#define tw_cf_if_err_then_log_why(err, then, lvl, fmt, ...)               \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_if_err_then_log_at_why(err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                       \
		if (tw_unlikely((err) != tw_ok)) {                          \
			{                                                       \
				then;                                               \
			}                                                       \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);   \
		}                                                           \
	})

#define tw_cf_with(var, val) tw_expr({ var = (val); })

#define tw_cf_with_log(var, val, lvl, err)    \
	tw_expr({                                 \
		var = (val);                          \
		_tw_cf_log_at(lvl, err, tw_location); \
	})

#define tw_cf_with_log_at(var, val, lvl, err, loc) \
	tw_expr({                                      \
		var = (val);                               \
		_tw_cf_log_at(lvl, err, loc);              \
	})

#define tw_cf_with_log_why(var, val, lvl, err, fmt, ...)              \
	tw_expr({                                                         \
		var = (val);                                                  \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
	})

#define tw_cf_with_log_at_why(var, val, lvl, err, loc, fmt, ...) \
	tw_expr({                                                    \
		var = (val);                                             \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);    \
	})

#define tw_cf_with_if(var, val, cond) \
	tw_expr({                         \
		if (cond) {                   \
			var = (val);              \
		}                             \
	})

#define tw_cf_with_if_log(var, val, cond, lvl, err) \
	tw_expr({                                       \
		if (cond) {                                 \
			var = (val);                            \
			_tw_cf_log_at(lvl, err, tw_location);   \
		}                                           \
	})

#define tw_cf_with_if_log_at(var, val, cond, lvl, err, loc) \
	tw_expr({                                               \
		if (cond) {                                         \
			var = (val);                                    \
			_tw_cf_log_at(lvl, err, loc);                   \
		}                                                   \
	})

#define tw_cf_with_if_log_why(var, val, cond, lvl, err, fmt, ...)         \
	tw_expr({                                                             \
		if (cond) {                                                       \
			var = (val);                                                  \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_if_log_at_why(var, val, cond, lvl, err, loc, fmt, ...) \
	tw_expr({                                                             \
		if (cond) {                                                       \
			var = (val);                                                  \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);         \
		}                                                                 \
	})

#define tw_cf_with_if_then(var, val, cond, then) \
	tw_expr({                                    \
		if (cond) {                              \
			var = (val);                         \
			{ then; }                            \
		}                                        \
	})

#define tw_cf_with_if_then_log(var, val, cond, then, lvl, err) \
	tw_expr({                                                  \
		if (cond) {                                            \
			var = (val);                                       \
			{ then; }                                          \
			_tw_cf_log_at(lvl, err, tw_location);              \
		}                                                      \
	})

#define tw_cf_with_if_then_log_at(var, val, cond, then, lvl, err, loc) \
	tw_expr({                                                          \
		if (cond) {                                                    \
			var = (val);                                               \
			{ then; }                                                  \
			_tw_cf_log_at(lvl, err, loc);                              \
		}                                                              \
	})

#define tw_cf_with_if_then_log_why(var, val, cond, then, lvl, err, fmt, ...) \
	tw_expr({                                                                \
		if (cond) {                                                          \
			var = (val);                                                     \
			{ then; }                                                        \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);    \
		}                                                                    \
	})

#define tw_cf_with_if_then_log_at_why(var, val, cond, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                        \
		if (cond) {                                                                  \
			var = (val);                                                             \
			{ then; }                                                                \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                    \
		}                                                                            \
	})

#define tw_cf_with_if_null(var, val, ptr) \
	tw_expr({                             \
		if (tw_unlikely((ptr) == NULL)) { \
			var = (val);                  \
		}                                 \
	})

#define tw_cf_with_if_null_log(var, val, ptr, lvl, err) \
	tw_expr({                                           \
		if (tw_unlikely((ptr) == NULL)) {               \
			var = (val);                                \
			_tw_cf_log_at(lvl, err, tw_location);       \
		}                                               \
	})

#define tw_cf_with_if_null_log_at(var, val, ptr, lvl, err, loc) \
	tw_expr({                                                   \
		if (tw_unlikely((ptr) == NULL)) {                       \
			var = (val);                                        \
			_tw_cf_log_at(lvl, err, loc);                       \
		}                                                       \
	})

#define tw_cf_with_if_null_log_why(var, val, ptr, lvl, err, fmt, ...)     \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			var = (val);                                                  \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_if_null_log_at_why(var, val, ptr, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                 \
		if (tw_unlikely((ptr) == NULL)) {                                     \
			var = (val);                                                      \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);             \
		}                                                                     \
	})

#define tw_cf_with_if_null_then(var, val, ptr, then) \
	tw_expr({                                        \
		if (tw_unlikely((ptr) == NULL)) {            \
			var = (val);                             \
			{ then; }                                \
		}                                            \
	})

#define tw_cf_with_if_null_then_log(var, val, ptr, then, lvl, err) \
	tw_expr({                                                      \
		if (tw_unlikely((ptr) == NULL)) {                          \
			var = (val);                                           \
			{ then; }                                              \
			_tw_cf_log_at(lvl, err, tw_location);                  \
		}                                                          \
	})

#define tw_cf_with_if_null_then_log_at(var, val, ptr, then, lvl, err, loc) \
	tw_expr({                                                              \
		if (tw_unlikely((ptr) == NULL)) {                                  \
			var = (val);                                                   \
			{ then; }                                                      \
			_tw_cf_log_at(lvl, err, loc);                                  \
		}                                                                  \
	})

#define tw_cf_with_if_null_then_log_why(var, val, ptr, then, lvl, err, fmt, ...) \
	tw_expr({                                                                    \
		if (tw_unlikely((ptr) == NULL)) {                                        \
			var = (val);                                                         \
			{ then; }                                                            \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);        \
		}                                                                        \
	})

#define tw_cf_with_if_null_then_log_at_why(var, val, ptr, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                            \
		if (tw_unlikely((ptr) == NULL)) {                                                \
			var = (val);                                                                 \
			{ then; }                                                                    \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                        \
		}                                                                                \
	})

#define tw_cf_with_if_err(var, val, err)   \
	tw_expr({                              \
		if (tw_unlikely((err) != tw_ok)) { \
			var = (val);                   \
		}                                  \
	})

#define tw_cf_with_if_err_log(var, val, err, lvl) \
	tw_expr({                                     \
		if (tw_unlikely((err) != tw_ok)) {        \
			var = (val);                          \
			_tw_cf_log_at(lvl, err, tw_location); \
		}                                         \
	})

#define tw_cf_with_if_err_log_at(var, val, err, lvl, loc) \
	tw_expr({                                             \
		if (tw_unlikely((err) != tw_ok)) {                \
			var = (val);                                  \
			_tw_cf_log_at(lvl, err, loc);                 \
		}                                                 \
	})

#define tw_cf_with_if_err_log_why(var, val, err, lvl, fmt, ...)           \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			var = (val);                                                  \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_if_err_log_at_why(var, val, err, lvl, loc, fmt, ...) \
	tw_expr({                                                           \
		if (tw_unlikely((err) != tw_ok)) {                              \
			var = (val);                                                \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);       \
		}                                                               \
	})

#define tw_cf_with_if_err_then(var, val, err, then) \
	tw_expr({                                       \
		if (tw_unlikely((err) != tw_ok)) {          \
			var = (val);                            \
			{ then; }                               \
		}                                           \
	})

#define tw_cf_with_if_err_then_log(var, val, err, then, lvl) \
	tw_expr({                                                \
		if (tw_unlikely((err) != tw_ok)) {                   \
			var = (val);                                     \
			{ then; }                                        \
			_tw_cf_log_at(lvl, err, tw_location);            \
		}                                                    \
	})

#define tw_cf_with_if_err_then_log_at(var, val, err, then, lvl, loc) \
	tw_expr({                                                        \
		if (tw_unlikely((err) != tw_ok)) {                           \
			var = (val);                                             \
			{ then; }                                                \
			_tw_cf_log_at(lvl, err, loc);                            \
		}                                                            \
	})

#define tw_cf_with_if_err_then_log_why(var, val, err, then, lvl, fmt, ...) \
	tw_expr({                                                              \
		if (tw_unlikely((err) != tw_ok)) {                                 \
			var = (val);                                                   \
			{ then; }                                                      \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);  \
		}                                                                  \
	})

#define tw_cf_with_if_err_then_log_at_why(var, val, err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                      \
		if (tw_unlikely((err) != tw_ok)) {                                         \
			var = (val);                                                           \
			{ then; }                                                              \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                  \
		}                                                                          \
	})

#define tw_cf_with_err(var, err) tw_expr({ var = (err); })

#define tw_cf_with_err_log(var, err, lvl)     \
	tw_expr({                                 \
		var = (err);                          \
		_tw_cf_log_at(lvl, err, tw_location); \
	})

#define tw_cf_with_err_log_at(var, err, lvl, loc) \
	tw_expr({                                     \
		var = (err);                              \
		_tw_cf_log_at(lvl, err, loc);             \
	})

#define tw_cf_with_err_log_why(var, err, lvl, fmt, ...)               \
	tw_expr({                                                         \
		var = (err);                                                  \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
	})

#define tw_cf_with_err_log_at_why(var, err, lvl, loc, fmt, ...) \
	tw_expr({                                                   \
		var = (err);                                            \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);   \
	})

#define tw_cf_with_err_if(var, err, cond) \
	tw_expr({                             \
		if (cond) {                       \
			var = (err);                  \
		}                                 \
	})

#define tw_cf_with_err_if_log(var, err, cond, lvl) \
	tw_expr({                                      \
		if (cond) {                                \
			var = (err);                           \
			_tw_cf_log_at(lvl, err, tw_location);  \
		}                                          \
	})

#define tw_cf_with_err_if_log_at(var, err, cond, lvl, loc) \
	tw_expr({                                              \
		if (cond) {                                        \
			var = (err);                                   \
			_tw_cf_log_at(lvl, err, loc);                  \
		}                                                  \
	})

#define tw_cf_with_err_if_log_why(var, err, cond, lvl, fmt, ...)          \
	tw_expr({                                                             \
		if (cond) {                                                       \
			var = (err);                                                  \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_err_if_log_at_why(var, err, cond, lvl, loc, fmt, ...) \
	tw_expr({                                                            \
		if (cond) {                                                      \
			var = (err);                                                 \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);        \
		}                                                                \
	})

#define tw_cf_with_err_if_then(var, err, cond, then) \
	tw_expr({                                        \
		if (cond) {                                  \
			var = (err);                             \
			{ then; }                                \
		}                                            \
	})

#define tw_cf_with_err_if_then_log(var, err, cond, then, lvl) \
	tw_expr({                                                 \
		if (cond) {                                           \
			var = (err);                                      \
			{ then; }                                         \
			_tw_cf_log_at(lvl, err, tw_location);             \
		}                                                     \
	})

#define tw_cf_with_err_if_then_log_at(var, err, cond, then, lvl, loc) \
	tw_expr({                                                         \
		if (cond) {                                                   \
			var = (err);                                              \
			{ then; }                                                 \
			_tw_cf_log_at(lvl, err, loc);                             \
		}                                                             \
	})

#define tw_cf_with_err_if_then_log_why(var, err, cond, then, lvl, fmt, ...) \
	tw_expr({                                                               \
		if (cond) {                                                         \
			var = (err);                                                    \
			{ then; }                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);   \
		}                                                                   \
	})

#define tw_cf_with_err_if_then_log_at_why(var, err, cond, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                       \
		if (cond) {                                                                 \
			var = (err);                                                            \
			{ then; }                                                               \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                   \
		}                                                                           \
	})

#define tw_cf_with_err_if_null(var, err, ptr) \
	tw_expr({                                 \
		if (tw_unlikely((ptr) == NULL)) {     \
			var = (err);                      \
		}                                     \
	})

#define tw_cf_with_err_if_null_log(var, err, ptr, lvl) \
	tw_expr({                                          \
		if (tw_unlikely((ptr) == NULL)) {              \
			var = (err);                               \
			_tw_cf_log_at(lvl, err, tw_location);      \
		}                                              \
	})

#define tw_cf_with_err_if_null_log_at(var, err, ptr, lvl, loc) \
	tw_expr({                                                  \
		if (tw_unlikely((ptr) == NULL)) {                      \
			var = (err);                                       \
			_tw_cf_log_at(lvl, err, loc);                      \
		}                                                      \
	})

#define tw_cf_with_err_if_null_log_why(var, err, ptr, lvl, fmt, ...)      \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			var = (err);                                                  \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_err_if_null_log_at_why(var, err, ptr, lvl, loc, fmt, ...) \
	tw_expr({                                                                \
		if (tw_unlikely((ptr) == NULL)) {                                    \
			var = (err);                                                     \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);            \
		}                                                                    \
	})

#define tw_cf_with_err_if_null_then(var, err, ptr, then) \
	tw_expr({                                            \
		if (tw_unlikely((ptr) == NULL)) {                \
			var = (err);                                 \
			{ then; }                                    \
		}                                                \
	})

#define tw_cf_with_err_if_null_then_log(var, err, ptr, then, lvl) \
	tw_expr({                                                     \
		if (tw_unlikely((ptr) == NULL)) {                         \
			var = (err);                                          \
			{ then; }                                             \
			_tw_cf_log_at(lvl, err, tw_location);                 \
		}                                                         \
	})

#define tw_cf_with_err_if_null_then_log_at(var, err, ptr, then, lvl, loc) \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			var = (err);                                                  \
			{ then; }                                                     \
			_tw_cf_log_at(lvl, err, loc);                                 \
		}                                                                 \
	})

#define tw_cf_with_err_if_null_then_log_why(var, err, ptr, then, lvl, fmt, ...) \
	tw_expr({                                                                   \
		if (tw_unlikely((ptr) == NULL)) {                                       \
			var = (err);                                                        \
			{ then; }                                                           \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);       \
		}                                                                       \
	})

#define tw_cf_with_err_if_null_then_log_at_why(var, err, ptr, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                           \
		if (tw_unlikely((ptr) == NULL)) {                                               \
			var = (err);                                                                \
			{ then; }                                                                   \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                       \
		}                                                                               \
	})

#define tw_cf_with_err_if_err(var, err)    \
	tw_expr({                              \
		if (tw_unlikely((err) != tw_ok)) { \
			var = (err);                   \
		}                                  \
	})

#define tw_cf_with_err_if_err_log(var, err, lvl)  \
	tw_expr({                                     \
		if (tw_unlikely((err) != tw_ok)) {        \
			var = (err);                          \
			_tw_cf_log_at(lvl, err, tw_location); \
		}                                         \
	})

#define tw_cf_with_err_if_err_log_at(var, err, lvl, loc) \
	tw_expr({                                            \
		if (tw_unlikely((err) != tw_ok)) {               \
			var = (err);                                 \
			_tw_cf_log_at(lvl, err, loc);                \
		}                                                \
	})

#define tw_cf_with_err_if_err_log_why(var, err, lvl, fmt, ...)            \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			var = (err);                                                  \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_err_if_err_log_at_why(var, err, lvl, loc, fmt, ...) \
	tw_expr({                                                          \
		if (tw_unlikely((err) != tw_ok)) {                             \
			var = (err);                                               \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);      \
		}                                                              \
	})

#define tw_cf_with_err_if_err_then(var, err, then) \
	tw_expr({                                      \
		if (tw_unlikely((err) != tw_ok)) {         \
			var = (err);                           \
			{ then; }                              \
		}                                          \
	})

#define tw_cf_with_err_if_err_then_log(var, err, then, lvl) \
	tw_expr({                                               \
		if (tw_unlikely((err) != tw_ok)) {                  \
			var = (err);                                    \
			{ then; }                                       \
			_tw_cf_log_at(lvl, err, tw_location);           \
		}                                                   \
	})

#define tw_cf_with_err_if_err_then_log_at(var, err, then, lvl, loc) \
	tw_expr({                                                       \
		if (tw_unlikely((err) != tw_ok)) {                          \
			var = (err);                                            \
			{ then; }                                               \
			_tw_cf_log_at(lvl, err, loc);                           \
		}                                                           \
	})

#define tw_cf_with_err_if_err_then_log_why(var, err, then, lvl, fmt, ...) \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			var = (err);                                                  \
			{ then; }                                                     \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_err_if_err_then_log_at_why(var, err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                     \
		if (tw_unlikely((err) != tw_ok)) {                                        \
			var = (err);                                                          \
			{ then; }                                                             \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                 \
		}                                                                         \
	})

#define tw_cf_with_null() tw_expr({})

#define tw_cf_with_null_log(lvl, err) tw_expr({ _tw_cf_log_at(lvl, err, tw_location); })

#define tw_cf_with_null_log_at(lvl, err, loc) tw_expr({ _tw_cf_log_at(lvl, err, loc); })

#define tw_cf_with_null_log_why(lvl, err, fmt, ...) \
	tw_expr({ _tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); })

#define tw_cf_with_null_log_at_why(lvl, err, loc, fmt, ...) \
	tw_expr({ _tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__); })

#define tw_cf_with_null_if(cond) \
	tw_expr({                    \
		if (cond) {              \
		}                        \
	})

#define tw_cf_with_null_if_log(cond, lvl, err)    \
	tw_expr({                                     \
		if (cond) {                               \
			_tw_cf_log_at(lvl, err, tw_location); \
		}                                         \
	})

#define tw_cf_with_null_if_log_at(cond, lvl, err, loc) \
	tw_expr({                                          \
		if (cond) {                                    \
			_tw_cf_log_at(lvl, err, loc);              \
		}                                              \
	})

#define tw_cf_with_null_if_log_why(cond, lvl, err, fmt, ...)              \
	tw_expr({                                                             \
		if (cond) {                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_null_if_log_at_why(cond, lvl, err, loc, fmt, ...) \
	tw_expr({                                                        \
		if (cond) {                                                  \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);    \
		}                                                            \
	})

#define tw_cf_with_null_if_then(cond, then) \
	tw_expr({                               \
		if (cond) {                         \
			{                               \
				then;                       \
			}                               \
		}                                   \
	})

#define tw_cf_with_null_if_then_log(cond, then, lvl, err) \
	tw_expr({                                             \
		if (cond) {                                       \
			{                                             \
				then;                                     \
			}                                             \
			_tw_cf_log_at(lvl, err, tw_location);         \
		}                                                 \
	})

#define tw_cf_with_null_if_then_log_at(cond, then, lvl, err, loc) \
	tw_expr({                                                     \
		if (cond) {                                               \
			{                                                     \
				then;                                             \
			}                                                     \
			_tw_cf_log_at(lvl, err, loc);                         \
		}                                                         \
	})

#define tw_cf_with_null_if_then_log_why(cond, then, lvl, err, fmt, ...)   \
	tw_expr({                                                             \
		if (cond) {                                                       \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_null_if_then_log_at_why(cond, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                   \
		if (cond) {                                                             \
			{                                                                   \
				then;                                                           \
			}                                                                   \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);               \
		}                                                                       \
	})

#define tw_cf_with_null_if_null(ptr)      \
	tw_expr({                             \
		if (tw_unlikely((ptr) == NULL)) { \
		}                                 \
	})

#define tw_cf_with_null_if_null_log(ptr, lvl, err) \
	tw_expr({                                      \
		if (tw_unlikely((ptr) == NULL)) {          \
			_tw_cf_log_at(lvl, err, tw_location);  \
		}                                          \
	})

#define tw_cf_with_null_if_null_log_at(ptr, lvl, err, loc) \
	tw_expr({                                              \
		if (tw_unlikely((ptr) == NULL)) {                  \
			_tw_cf_log_at(lvl, err, loc);                  \
		}                                                  \
	})

#define tw_cf_with_null_if_null_log_why(ptr, lvl, err, fmt, ...)          \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_null_if_null_log_at_why(ptr, lvl, err, loc, fmt, ...) \
	tw_expr({                                                            \
		if (tw_unlikely((ptr) == NULL)) {                                \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);        \
		}                                                                \
	})

#define tw_cf_with_null_if_null_then(ptr, then) \
	tw_expr({                                   \
		if (tw_unlikely((ptr) == NULL)) {       \
			{                                   \
				then;                           \
			}                                   \
		}                                       \
	})

#define tw_cf_with_null_if_null_then_log(ptr, then, lvl, err) \
	tw_expr({                                                 \
		if (tw_unlikely((ptr) == NULL)) {                     \
			{                                                 \
				then;                                         \
			}                                                 \
			_tw_cf_log_at(lvl, err, tw_location);             \
		}                                                     \
	})

#define tw_cf_with_null_if_null_then_log_at(ptr, then, lvl, err, loc) \
	tw_expr({                                                         \
		if (tw_unlikely((ptr) == NULL)) {                             \
			{                                                         \
				then;                                                 \
			}                                                         \
			_tw_cf_log_at(lvl, err, loc);                             \
		}                                                             \
	})

#define tw_cf_with_null_if_null_then_log_why(ptr, then, lvl, err, fmt, ...) \
	tw_expr({                                                               \
		if (tw_unlikely((ptr) == NULL)) {                                   \
			{                                                               \
				then;                                                       \
			}                                                               \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);   \
		}                                                                   \
	})

#define tw_cf_with_null_if_null_then_log_at_why(ptr, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                       \
		if (tw_unlikely((ptr) == NULL)) {                                           \
			{                                                                       \
				then;                                                               \
			}                                                                       \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                   \
		}                                                                           \
	})

#define tw_cf_with_null_if_err(err)        \
	tw_expr({                              \
		if (tw_unlikely((err) != tw_ok)) { \
		}                                  \
	})

#define tw_cf_with_null_if_err_log(err, lvl)      \
	tw_expr({                                     \
		if (tw_unlikely((err) != tw_ok)) {        \
			_tw_cf_log_at(lvl, err, tw_location); \
		}                                         \
	})

#define tw_cf_with_null_if_err_log_at(err, lvl, loc) \
	tw_expr({                                        \
		if (tw_unlikely((err) != tw_ok)) {           \
			_tw_cf_log_at(lvl, err, loc);            \
		}                                            \
	})

#define tw_cf_with_null_if_err_log_why(err, lvl, fmt, ...)                \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_null_if_err_log_at_why(err, lvl, loc, fmt, ...) \
	tw_expr({                                                      \
		if (tw_unlikely((err) != tw_ok)) {                         \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);  \
		}                                                          \
	})

#define tw_cf_with_null_if_err_then(err, then) \
	tw_expr({                                  \
		if (tw_unlikely((err) != tw_ok)) {     \
			{                                  \
				then;                          \
			}                                  \
		}                                      \
	})

#define tw_cf_with_null_if_err_then_log(err, then, lvl) \
	tw_expr({                                           \
		if (tw_unlikely((err) != tw_ok)) {              \
			{                                           \
				then;                                   \
			}                                           \
			_tw_cf_log_at(lvl, err, tw_location);       \
		}                                               \
	})

#define tw_cf_with_null_if_err_then_log_at(err, then, lvl, loc) \
	tw_expr({                                                   \
		if (tw_unlikely((err) != tw_ok)) {                      \
			{                                                   \
				then;                                           \
			}                                                   \
			_tw_cf_log_at(lvl, err, loc);                       \
		}                                                       \
	})

#define tw_cf_with_null_if_err_then_log_why(err, then, lvl, fmt, ...)     \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		}                                                                 \
	})

#define tw_cf_with_null_if_err_then_log_at_why(err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                 \
		if (tw_unlikely((err) != tw_ok)) {                                    \
			{                                                                 \
				then;                                                         \
			}                                                                 \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);             \
		}                                                                     \
	})

#define tw_cf_goto(label) tw_expr({ goto label; })

#define tw_cf_goto_log(label, lvl, err)       \
	tw_expr({                                 \
		_tw_cf_log_at(lvl, err, tw_location); \
		goto label;                           \
	})

#define tw_cf_goto_log_at(label, lvl, err, loc) \
	tw_expr({                                   \
		_tw_cf_log_at(lvl, err, loc);           \
		goto label;                             \
	})

#define tw_cf_goto_log_why(label, lvl, err, fmt, ...)                 \
	tw_expr({                                                         \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		goto label;                                                   \
	})

#define tw_cf_goto_log_at_why(label, lvl, err, loc, fmt, ...) \
	tw_expr({                                                 \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__); \
		goto label;                                           \
	})

#define tw_cf_goto_if(label, cond) \
	tw_expr({                      \
		if (cond) {                \
			goto label;            \
		}                          \
	})

#define tw_cf_goto_if_log(label, cond, lvl, err)  \
	tw_expr({                                     \
		if (cond) {                               \
			_tw_cf_log_at(lvl, err, tw_location); \
			goto label;                           \
		}                                         \
	})

#define tw_cf_goto_if_log_at(label, cond, lvl, err, loc) \
	tw_expr({                                            \
		if (cond) {                                      \
			_tw_cf_log_at(lvl, err, loc);                \
			goto label;                                  \
		}                                                \
	})

#define tw_cf_goto_if_log_why(label, cond, lvl, err, fmt, ...)            \
	tw_expr({                                                             \
		if (cond) {                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			goto label;                                                   \
		}                                                                 \
	})

#define tw_cf_goto_if_log_at_why(label, cond, lvl, err, loc, fmt, ...) \
	tw_expr({                                                          \
		if (cond) {                                                    \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);      \
			goto label;                                                \
		}                                                              \
	})

#define tw_cf_goto_if_then(label, cond, then) \
	tw_expr({                                 \
		if (cond) {                           \
			{                                 \
				then;                         \
			}                                 \
			goto label;                       \
		}                                     \
	})

#define tw_cf_goto_if_then_log(label, cond, then, lvl, err) \
	tw_expr({                                               \
		if (cond) {                                         \
			{                                               \
				then;                                       \
			}                                               \
			_tw_cf_log_at(lvl, err, tw_location);           \
			goto label;                                     \
		}                                                   \
	})

#define tw_cf_goto_if_then_log_at(label, cond, then, lvl, err, loc) \
	tw_expr({                                                       \
		if (cond) {                                                 \
			{                                                       \
				then;                                               \
			}                                                       \
			_tw_cf_log_at(lvl, err, loc);                           \
			goto label;                                             \
		}                                                           \
	})

#define tw_cf_goto_if_then_log_why(label, cond, then, lvl, err, fmt, ...) \
	tw_expr({                                                             \
		if (cond) {                                                       \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			goto label;                                                   \
		}                                                                 \
	})

#define tw_cf_goto_if_then_log_at_why(label, cond, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                     \
		if (cond) {                                                               \
			{                                                                     \
				then;                                                             \
			}                                                                     \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                 \
			goto label;                                                           \
		}                                                                         \
	})

#define tw_cf_goto_if_null(label, ptr)    \
	tw_expr({                             \
		if (tw_unlikely((ptr) == NULL)) { \
			goto label;                   \
		}                                 \
	})

#define tw_cf_goto_if_null_log(label, ptr, lvl, err) \
	tw_expr({                                        \
		if (tw_unlikely((ptr) == NULL)) {            \
			_tw_cf_log_at(lvl, err, tw_location);    \
			goto label;                              \
		}                                            \
	})

#define tw_cf_goto_if_null_log_at(label, ptr, lvl, err, loc) \
	tw_expr({                                                \
		if (tw_unlikely((ptr) == NULL)) {                    \
			_tw_cf_log_at(lvl, err, loc);                    \
			goto label;                                      \
		}                                                    \
	})

#define tw_cf_goto_if_null_log_why(label, ptr, lvl, err, fmt, ...)        \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			goto label;                                                   \
		}                                                                 \
	})

#define tw_cf_goto_if_null_log_at_why(label, ptr, lvl, err, loc, fmt, ...) \
	tw_expr({                                                              \
		if (tw_unlikely((ptr) == NULL)) {                                  \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);          \
			goto label;                                                    \
		}                                                                  \
	})

#define tw_cf_goto_if_null_then(label, ptr, then) \
	tw_expr({                                     \
		if (tw_unlikely((ptr) == NULL)) {         \
			{                                     \
				then;                             \
			}                                     \
			goto label;                           \
		}                                         \
	})

#define tw_cf_goto_if_null_then_log(label, ptr, then, lvl, err) \
	tw_expr({                                                   \
		if (tw_unlikely((ptr) == NULL)) {                       \
			{                                                   \
				then;                                           \
			}                                                   \
			_tw_cf_log_at(lvl, err, tw_location);               \
			goto label;                                         \
		}                                                       \
	})

#define tw_cf_goto_if_null_then_log_at(label, ptr, then, lvl, err, loc) \
	tw_expr({                                                           \
		if (tw_unlikely((ptr) == NULL)) {                               \
			{                                                           \
				then;                                                   \
			}                                                           \
			_tw_cf_log_at(lvl, err, loc);                               \
			goto label;                                                 \
		}                                                               \
	})

#define tw_cf_goto_if_null_then_log_why(label, ptr, then, lvl, err, fmt, ...) \
	tw_expr({                                                                 \
		if (tw_unlikely((ptr) == NULL)) {                                     \
			{                                                                 \
				then;                                                         \
			}                                                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);     \
			goto label;                                                       \
		}                                                                     \
	})

#define tw_cf_goto_if_null_then_log_at_why(label, ptr, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                         \
		if (tw_unlikely((ptr) == NULL)) {                                             \
			{                                                                         \
				then;                                                                 \
			}                                                                         \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                     \
			goto label;                                                               \
		}                                                                             \
	})

#define tw_cf_goto_if_err(label, err)      \
	tw_expr({                              \
		if (tw_unlikely((err) != tw_ok)) { \
			goto label;                    \
		}                                  \
	})

#define tw_cf_goto_if_err_log(label, err, lvl)    \
	tw_expr({                                     \
		if (tw_unlikely((err) != tw_ok)) {        \
			_tw_cf_log_at(lvl, err, tw_location); \
			goto label;                           \
		}                                         \
	})

#define tw_cf_goto_if_err_log_at(label, err, lvl, loc) \
	tw_expr({                                          \
		if (tw_unlikely((err) != tw_ok)) {             \
			_tw_cf_log_at(lvl, err, loc);              \
			goto label;                                \
		}                                              \
	})

#define tw_cf_goto_if_err_log_why(label, err, lvl, fmt, ...)              \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			goto label;                                                   \
		}                                                                 \
	})

#define tw_cf_goto_if_err_log_at_why(label, err, lvl, loc, fmt, ...) \
	tw_expr({                                                        \
		if (tw_unlikely((err) != tw_ok)) {                           \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);    \
			goto label;                                              \
		}                                                            \
	})

#define tw_cf_goto_if_err_then(label, err, then) \
	tw_expr({                                    \
		if (tw_unlikely((err) != tw_ok)) {       \
			{                                    \
				then;                            \
			}                                    \
			goto label;                          \
		}                                        \
	})

#define tw_cf_goto_if_err_then_log(label, err, then, lvl) \
	tw_expr({                                             \
		if (tw_unlikely((err) != tw_ok)) {                \
			{                                             \
				then;                                     \
			}                                             \
			_tw_cf_log_at(lvl, err, tw_location);         \
			goto label;                                   \
		}                                                 \
	})

#define tw_cf_goto_if_err_then_log_at(label, err, then, lvl, loc) \
	tw_expr({                                                     \
		if (tw_unlikely((err) != tw_ok)) {                        \
			{                                                     \
				then;                                             \
			}                                                     \
			_tw_cf_log_at(lvl, err, loc);                         \
			goto label;                                           \
		}                                                         \
	})

#define tw_cf_goto_if_err_then_log_why(label, err, then, lvl, fmt, ...)   \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			goto label;                                                   \
		}                                                                 \
	})

#define tw_cf_goto_if_err_then_log_at_why(label, err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                   \
		if (tw_unlikely((err) != tw_ok)) {                                      \
			{                                                                   \
				then;                                                           \
			}                                                                   \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);               \
			goto label;                                                         \
		}                                                                       \
	})

#define tw_cf_goto_with(label, var, val) \
	tw_expr({                            \
		var = (val);                     \
		goto label;                      \
	})

#define tw_cf_goto_with_log(label, var, val, lvl, err) \
	tw_expr({                                          \
		var = (val);                                   \
		_tw_cf_log_at(lvl, err, tw_location);          \
		goto label;                                    \
	})

#define tw_cf_goto_with_log_at(label, var, val, lvl, err, loc) \
	tw_expr({                                                  \
		var = (val);                                           \
		_tw_cf_log_at(lvl, err, loc);                          \
		goto label;                                            \
	})

#define tw_cf_goto_with_log_why(label, var, val, lvl, err, fmt, ...)  \
	tw_expr({                                                         \
		var = (val);                                                  \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		goto label;                                                   \
	})

#define tw_cf_goto_with_log_at_why(label, var, val, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                \
		var = (val);                                                         \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                \
		goto label;                                                          \
	})

#define tw_cf_goto_with_if(label, var, val, cond) \
	tw_expr({                                     \
		if (cond) {                               \
			var = (val);                          \
			goto label;                           \
		}                                         \
	})

#define tw_cf_goto_with_if_log(label, var, val, cond, lvl, err) \
	tw_expr({                                                   \
		if (cond) {                                             \
			var = (val);                                        \
			_tw_cf_log_at(lvl, err, tw_location);               \
			goto label;                                         \
		}                                                       \
	})

#define tw_cf_goto_with_if_log_at(label, var, val, cond, lvl, err, loc) \
	tw_expr({                                                           \
		if (cond) {                                                     \
			var = (val);                                                \
			_tw_cf_log_at(lvl, err, loc);                               \
			goto label;                                                 \
		}                                                               \
	})

#define tw_cf_goto_with_if_log_why(label, var, val, cond, lvl, err, fmt, ...) \
	tw_expr({                                                                 \
		if (cond) {                                                           \
			var = (val);                                                      \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);     \
			goto label;                                                       \
		}                                                                     \
	})

#define tw_cf_goto_with_if_log_at_why(label, var, val, cond, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                         \
		if (cond) {                                                                   \
			var = (val);                                                              \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                     \
			goto label;                                                               \
		}                                                                             \
	})

#define tw_cf_goto_with_if_then(label, var, val, cond, then) \
	tw_expr({                                                \
		if (cond) {                                          \
			var = (val);                                     \
			{ then; }                                        \
			goto label;                                      \
		}                                                    \
	})

#define tw_cf_goto_with_if_then_log(label, var, val, cond, then, lvl, err) \
	tw_expr({                                                              \
		if (cond) {                                                        \
			var = (val);                                                   \
			{ then; }                                                      \
			_tw_cf_log_at(lvl, err, tw_location);                          \
			goto label;                                                    \
		}                                                                  \
	})

#define tw_cf_goto_with_if_then_log_at(label, var, val, cond, then, lvl, err, loc) \
	tw_expr({                                                                      \
		if (cond) {                                                                \
			var = (val);                                                           \
			{ then; }                                                              \
			_tw_cf_log_at(lvl, err, loc);                                          \
			goto label;                                                            \
		}                                                                          \
	})

#define tw_cf_goto_with_if_then_log_why(label, var, val, cond, then, lvl, err, fmt, ...) \
	tw_expr({                                                                            \
		if (cond) {                                                                      \
			var = (val);                                                                 \
			{ then; }                                                                    \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);                \
			goto label;                                                                  \
		}                                                                                \
	})

#define tw_cf_goto_with_if_then_log_at_why(label, var, val, cond, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                                    \
		if (cond) {                                                                              \
			var = (val);                                                                         \
			{ then; }                                                                            \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                                \
			goto label;                                                                          \
		}                                                                                        \
	})

#define tw_cf_goto_with_if_null(label, var, val, ptr) \
	tw_expr({                                         \
		if (tw_unlikely((ptr) == NULL)) {             \
			var = (val);                              \
			goto label;                               \
		}                                             \
	})

#define tw_cf_goto_with_if_null_log(label, var, val, ptr, lvl, err) \
	tw_expr({                                                       \
		if (tw_unlikely((ptr) == NULL)) {                           \
			var = (val);                                            \
			_tw_cf_log_at(lvl, err, tw_location);                   \
			goto label;                                             \
		}                                                           \
	})

#define tw_cf_goto_with_if_null_log_at(label, var, val, ptr, lvl, err, loc) \
	tw_expr({                                                               \
		if (tw_unlikely((ptr) == NULL)) {                                   \
			var = (val);                                                    \
			_tw_cf_log_at(lvl, err, loc);                                   \
			goto label;                                                     \
		}                                                                   \
	})

#define tw_cf_goto_with_if_null_log_why(label, var, val, ptr, lvl, err, fmt, ...) \
	tw_expr({                                                                     \
		if (tw_unlikely((ptr) == NULL)) {                                         \
			var = (val);                                                          \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);         \
			goto label;                                                           \
		}                                                                         \
	})

#define tw_cf_goto_with_if_null_log_at_why(label, var, val, ptr, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                                 \
			var = (val);                                                                  \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                         \
			goto label;                                                                   \
		}                                                                                 \
	})

#define tw_cf_goto_with_if_null_then(label, var, val, ptr, then) \
	tw_expr({                                                    \
		if (tw_unlikely((ptr) == NULL)) {                        \
			var = (val);                                         \
			{ then; }                                            \
			goto label;                                          \
		}                                                        \
	})

#define tw_cf_goto_with_if_null_then_log(label, var, val, ptr, then, lvl, err) \
	tw_expr({                                                                  \
		if (tw_unlikely((ptr) == NULL)) {                                      \
			var = (val);                                                       \
			{ then; }                                                          \
			_tw_cf_log_at(lvl, err, tw_location);                              \
			goto label;                                                        \
		}                                                                      \
	})

#define tw_cf_goto_with_if_null_then_log_at(label, var, val, ptr, then, lvl, err, loc) \
	tw_expr({                                                                          \
		if (tw_unlikely((ptr) == NULL)) {                                              \
			var = (val);                                                               \
			{ then; }                                                                  \
			_tw_cf_log_at(lvl, err, loc);                                              \
			goto label;                                                                \
		}                                                                              \
	})

#define tw_cf_goto_with_if_null_then_log_why(label, var, val, ptr, then, lvl, err, fmt, ...) \
	tw_expr({                                                                                \
		if (tw_unlikely((ptr) == NULL)) {                                                    \
			var = (val);                                                                     \
			{ then; }                                                                        \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);                    \
			goto label;                                                                      \
		}                                                                                    \
	})

#define tw_cf_goto_with_if_null_then_log_at_why(label, var, val, ptr, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                                        \
		if (tw_unlikely((ptr) == NULL)) {                                                            \
			var = (val);                                                                             \
			{ then; }                                                                                \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                                    \
			goto label;                                                                              \
		}                                                                                            \
	})

#define tw_cf_goto_with_if_err(label, var, val, err) \
	tw_expr({                                        \
		if (tw_unlikely((err) != tw_ok)) {           \
			var = (val);                             \
			goto label;                              \
		}                                            \
	})

#define tw_cf_goto_with_if_err_log(label, var, val, err, lvl) \
	tw_expr({                                                 \
		if (tw_unlikely((err) != tw_ok)) {                    \
			var = (val);                                      \
			_tw_cf_log_at(lvl, err, tw_location);             \
			goto label;                                       \
		}                                                     \
	})

#define tw_cf_goto_with_if_err_log_at(label, var, val, err, lvl, loc) \
	tw_expr({                                                         \
		if (tw_unlikely((err) != tw_ok)) {                            \
			var = (val);                                              \
			_tw_cf_log_at(lvl, err, loc);                             \
			goto label;                                               \
		}                                                             \
	})

#define tw_cf_goto_with_if_err_log_why(label, var, val, err, lvl, fmt, ...) \
	tw_expr({                                                               \
		if (tw_unlikely((err) != tw_ok)) {                                  \
			var = (val);                                                    \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);   \
			goto label;                                                     \
		}                                                                   \
	})

#define tw_cf_goto_with_if_err_log_at_why(label, var, val, err, lvl, loc, fmt, ...) \
	tw_expr({                                                                       \
		if (tw_unlikely((err) != tw_ok)) {                                          \
			var = (val);                                                            \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                   \
			goto label;                                                             \
		}                                                                           \
	})

#define tw_cf_goto_with_if_err_then(label, var, val, err, then) \
	tw_expr({                                                   \
		if (tw_unlikely((err) != tw_ok)) {                      \
			var = (val);                                        \
			{ then; }                                           \
			goto label;                                         \
		}                                                       \
	})

#define tw_cf_goto_with_if_err_then_log(label, var, val, err, then, lvl) \
	tw_expr({                                                            \
		if (tw_unlikely((err) != tw_ok)) {                               \
			var = (val);                                                 \
			{ then; }                                                    \
			_tw_cf_log_at(lvl, err, tw_location);                        \
			goto label;                                                  \
		}                                                                \
	})

#define tw_cf_goto_with_if_err_then_log_at(label, var, val, err, then, lvl, loc) \
	tw_expr({                                                                    \
		if (tw_unlikely((err) != tw_ok)) {                                       \
			var = (val);                                                         \
			{ then; }                                                            \
			_tw_cf_log_at(lvl, err, loc);                                        \
			goto label;                                                          \
		}                                                                        \
	})

#define tw_cf_goto_with_if_err_then_log_why(label, var, val, err, then, lvl, fmt, ...) \
	tw_expr({                                                                          \
		if (tw_unlikely((err) != tw_ok)) {                                             \
			var = (val);                                                               \
			{ then; }                                                                  \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);              \
			goto label;                                                                \
		}                                                                              \
	})

#define tw_cf_goto_with_if_err_then_log_at_why(label, var, val, err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                                  \
		if (tw_unlikely((err) != tw_ok)) {                                                     \
			var = (val);                                                                       \
			{ then; }                                                                          \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                              \
			goto label;                                                                        \
		}                                                                                      \
	})

#define tw_cf_goto_with_err(label, var, err) \
	tw_expr({                                \
		var = (err);                         \
		goto label;                          \
	})

#define tw_cf_goto_with_err_log(label, var, err, lvl) \
	tw_expr({                                         \
		var = (err);                                  \
		_tw_cf_log_at(lvl, err, tw_location);         \
		goto label;                                   \
	})

#define tw_cf_goto_with_err_log_at(label, var, err, lvl, loc) \
	tw_expr({                                                 \
		var = (err);                                          \
		_tw_cf_log_at(lvl, err, loc);                         \
		goto label;                                           \
	})

#define tw_cf_goto_with_err_log_why(label, var, err, lvl, fmt, ...)   \
	tw_expr({                                                         \
		var = (err);                                                  \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		goto label;                                                   \
	})

#define tw_cf_goto_with_err_log_at_why(label, var, err, lvl, loc, fmt, ...) \
	tw_expr({                                                               \
		var = (err);                                                        \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);               \
		goto label;                                                         \
	})

#define tw_cf_goto_with_err_if(label, var, err, cond) \
	tw_expr({                                         \
		if (cond) {                                   \
			var = (err);                              \
			goto label;                               \
		}                                             \
	})

#define tw_cf_goto_with_err_if_log(label, var, err, cond, lvl) \
	tw_expr({                                                  \
		if (cond) {                                            \
			var = (err);                                       \
			_tw_cf_log_at(lvl, err, tw_location);              \
			goto label;                                        \
		}                                                      \
	})

#define tw_cf_goto_with_err_if_log_at(label, var, err, cond, lvl, loc) \
	tw_expr({                                                          \
		if (cond) {                                                    \
			var = (err);                                               \
			_tw_cf_log_at(lvl, err, loc);                              \
			goto label;                                                \
		}                                                              \
	})

#define tw_cf_goto_with_err_if_log_why(label, var, err, cond, lvl, fmt, ...) \
	tw_expr({                                                                \
		if (cond) {                                                          \
			var = (err);                                                     \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);    \
			goto label;                                                      \
		}                                                                    \
	})

#define tw_cf_goto_with_err_if_log_at_why(label, var, err, cond, lvl, loc, fmt, ...) \
	tw_expr({                                                                        \
		if (cond) {                                                                  \
			var = (err);                                                             \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                    \
			goto label;                                                              \
		}                                                                            \
	})

#define tw_cf_goto_with_err_if_then(label, var, err, cond, then) \
	tw_expr({                                                    \
		if (cond) {                                              \
			var = (err);                                         \
			{ then; }                                            \
			goto label;                                          \
		}                                                        \
	})

#define tw_cf_goto_with_err_if_then_log(label, var, err, cond, then, lvl) \
	tw_expr({                                                             \
		if (cond) {                                                       \
			var = (err);                                                  \
			{ then; }                                                     \
			_tw_cf_log_at(lvl, err, tw_location);                         \
			goto label;                                                   \
		}                                                                 \
	})

#define tw_cf_goto_with_err_if_then_log_at(label, var, err, cond, then, lvl, loc) \
	tw_expr({                                                                     \
		if (cond) {                                                               \
			var = (err);                                                          \
			{ then; }                                                             \
			_tw_cf_log_at(lvl, err, loc);                                         \
			goto label;                                                           \
		}                                                                         \
	})

#define tw_cf_goto_with_err_if_then_log_why(label, var, err, cond, then, lvl, fmt, ...) \
	tw_expr({                                                                           \
		if (cond) {                                                                     \
			var = (err);                                                                \
			{ then; }                                                                   \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);               \
			goto label;                                                                 \
		}                                                                               \
	})

#define tw_cf_goto_with_err_if_then_log_at_why(label, var, err, cond, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                                   \
		if (cond) {                                                                             \
			var = (err);                                                                        \
			{ then; }                                                                           \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                               \
			goto label;                                                                         \
		}                                                                                       \
	})

#define tw_cf_goto_with_err_if_null(label, var, err, ptr) \
	tw_expr({                                             \
		if (tw_unlikely((ptr) == NULL)) {                 \
			var = (err);                                  \
			goto label;                                   \
		}                                                 \
	})

#define tw_cf_goto_with_err_if_null_log(label, var, err, ptr, lvl) \
	tw_expr({                                                      \
		if (tw_unlikely((ptr) == NULL)) {                          \
			var = (err);                                           \
			_tw_cf_log_at(lvl, err, tw_location);                  \
			goto label;                                            \
		}                                                          \
	})

#define tw_cf_goto_with_err_if_null_log_at(label, var, err, ptr, lvl, loc) \
	tw_expr({                                                              \
		if (tw_unlikely((ptr) == NULL)) {                                  \
			var = (err);                                                   \
			_tw_cf_log_at(lvl, err, loc);                                  \
			goto label;                                                    \
		}                                                                  \
	})

#define tw_cf_goto_with_err_if_null_log_why(label, var, err, ptr, lvl, fmt, ...) \
	tw_expr({                                                                    \
		if (tw_unlikely((ptr) == NULL)) {                                        \
			var = (err);                                                         \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);        \
			goto label;                                                          \
		}                                                                        \
	})

#define tw_cf_goto_with_err_if_null_log_at_why(label, var, err, ptr, lvl, loc, fmt, ...) \
	tw_expr({                                                                            \
		if (tw_unlikely((ptr) == NULL)) {                                                \
			var = (err);                                                                 \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                        \
			goto label;                                                                  \
		}                                                                                \
	})

#define tw_cf_goto_with_err_if_null_then(label, var, err, ptr, then) \
	tw_expr({                                                        \
		if (tw_unlikely((ptr) == NULL)) {                            \
			var = (err);                                             \
			{ then; }                                                \
			goto label;                                              \
		}                                                            \
	})

#define tw_cf_goto_with_err_if_null_then_log(label, var, err, ptr, then, lvl) \
	tw_expr({                                                                 \
		if (tw_unlikely((ptr) == NULL)) {                                     \
			var = (err);                                                      \
			{ then; }                                                         \
			_tw_cf_log_at(lvl, err, tw_location);                             \
			goto label;                                                       \
		}                                                                     \
	})

#define tw_cf_goto_with_err_if_null_then_log_at(label, var, err, ptr, then, lvl, loc) \
	tw_expr({                                                                         \
		if (tw_unlikely((ptr) == NULL)) {                                             \
			var = (err);                                                              \
			{ then; }                                                                 \
			_tw_cf_log_at(lvl, err, loc);                                             \
			goto label;                                                               \
		}                                                                             \
	})

#define tw_cf_goto_with_err_if_null_then_log_why(label, var, err, ptr, then, lvl, fmt, ...) \
	tw_expr({                                                                               \
		if (tw_unlikely((ptr) == NULL)) {                                                   \
			var = (err);                                                                    \
			{ then; }                                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);                   \
			goto label;                                                                     \
		}                                                                                   \
	})

#define tw_cf_goto_with_err_if_null_then_log_at_why(label, var, err, ptr, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                                       \
		if (tw_unlikely((ptr) == NULL)) {                                                           \
			var = (err);                                                                            \
			{ then; }                                                                               \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                                   \
			goto label;                                                                             \
		}                                                                                           \
	})

#define tw_cf_goto_with_err_if_err(label, var, err) \
	tw_expr({                                       \
		if (tw_unlikely((err) != tw_ok)) {          \
			var = (err);                            \
			goto label;                             \
		}                                           \
	})

#define tw_cf_goto_with_err_if_err_log(label, var, err, lvl) \
	tw_expr({                                                \
		if (tw_unlikely((err) != tw_ok)) {                   \
			var = (err);                                     \
			_tw_cf_log_at(lvl, err, tw_location);            \
			goto label;                                      \
		}                                                    \
	})

#define tw_cf_goto_with_err_if_err_log_at(label, var, err, lvl, loc) \
	tw_expr({                                                        \
		if (tw_unlikely((err) != tw_ok)) {                           \
			var = (err);                                             \
			_tw_cf_log_at(lvl, err, loc);                            \
			goto label;                                              \
		}                                                            \
	})

#define tw_cf_goto_with_err_if_err_log_why(label, var, err, lvl, fmt, ...) \
	tw_expr({                                                              \
		if (tw_unlikely((err) != tw_ok)) {                                 \
			var = (err);                                                   \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);  \
			goto label;                                                    \
		}                                                                  \
	})

#define tw_cf_goto_with_err_if_err_log_at_why(label, var, err, lvl, loc, fmt, ...) \
	tw_expr({                                                                      \
		if (tw_unlikely((err) != tw_ok)) {                                         \
			var = (err);                                                           \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                  \
			goto label;                                                            \
		}                                                                          \
	})

#define tw_cf_goto_with_err_if_err_then(label, var, err, then) \
	tw_expr({                                                  \
		if (tw_unlikely((err) != tw_ok)) {                     \
			var = (err);                                       \
			{ then; }                                          \
			goto label;                                        \
		}                                                      \
	})

#define tw_cf_goto_with_err_if_err_then_log(label, var, err, then, lvl) \
	tw_expr({                                                           \
		if (tw_unlikely((err) != tw_ok)) {                              \
			var = (err);                                                \
			{ then; }                                                   \
			_tw_cf_log_at(lvl, err, tw_location);                       \
			goto label;                                                 \
		}                                                               \
	})

#define tw_cf_goto_with_err_if_err_then_log_at(label, var, err, then, lvl, loc) \
	tw_expr({                                                                   \
		if (tw_unlikely((err) != tw_ok)) {                                      \
			var = (err);                                                        \
			{ then; }                                                           \
			_tw_cf_log_at(lvl, err, loc);                                       \
			goto label;                                                         \
		}                                                                       \
	})

#define tw_cf_goto_with_err_if_err_then_log_why(label, var, err, then, lvl, fmt, ...) \
	tw_expr({                                                                         \
		if (tw_unlikely((err) != tw_ok)) {                                            \
			var = (err);                                                              \
			{ then; }                                                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);             \
			goto label;                                                               \
		}                                                                             \
	})

#define tw_cf_goto_with_err_if_err_then_log_at_why(label, var, err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                                 \
		if (tw_unlikely((err) != tw_ok)) {                                                    \
			var = (err);                                                                      \
			{ then; }                                                                         \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                             \
			goto label;                                                                       \
		}                                                                                     \
	})

#define tw_cf_goto_with_null(label) tw_expr({ goto label; })

#define tw_cf_goto_with_null_log(label, lvl, err) \
	tw_expr({                                     \
		_tw_cf_log_at(lvl, err, tw_location);     \
		goto label;                               \
	})

#define tw_cf_goto_with_null_log_at(label, lvl, err, loc) \
	tw_expr({                                             \
		_tw_cf_log_at(lvl, err, loc);                     \
		goto label;                                       \
	})

#define tw_cf_goto_with_null_log_why(label, lvl, err, fmt, ...)       \
	tw_expr({                                                         \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		goto label;                                                   \
	})

#define tw_cf_goto_with_null_log_at_why(label, lvl, err, loc, fmt, ...) \
	tw_expr({                                                           \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);           \
		goto label;                                                     \
	})

#define tw_cf_goto_with_null_if(label, cond) \
	tw_expr({                                \
		if (cond) {                          \
			goto label;                      \
		}                                    \
	})

#define tw_cf_goto_with_null_if_log(label, cond, lvl, err) \
	tw_expr({                                              \
		if (cond) {                                        \
			_tw_cf_log_at(lvl, err, tw_location);          \
			goto label;                                    \
		}                                                  \
	})

#define tw_cf_goto_with_null_if_log_at(label, cond, lvl, err, loc) \
	tw_expr({                                                      \
		if (cond) {                                                \
			_tw_cf_log_at(lvl, err, loc);                          \
			goto label;                                            \
		}                                                          \
	})

#define tw_cf_goto_with_null_if_log_why(label, cond, lvl, err, fmt, ...)  \
	tw_expr({                                                             \
		if (cond) {                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			goto label;                                                   \
		}                                                                 \
	})

#define tw_cf_goto_with_null_if_log_at_why(label, cond, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                    \
		if (cond) {                                                              \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                \
			goto label;                                                          \
		}                                                                        \
	})

#define tw_cf_goto_with_null_if_then(label, cond, then) \
	tw_expr({                                           \
		if (cond) {                                     \
			{                                           \
				then;                                   \
			}                                           \
			goto label;                                 \
		}                                               \
	})

#define tw_cf_goto_with_null_if_then_log(label, cond, then, lvl, err) \
	tw_expr({                                                         \
		if (cond) {                                                   \
			{                                                         \
				then;                                                 \
			}                                                         \
			_tw_cf_log_at(lvl, err, tw_location);                     \
			goto label;                                               \
		}                                                             \
	})

#define tw_cf_goto_with_null_if_then_log_at(label, cond, then, lvl, err, loc) \
	tw_expr({                                                                 \
		if (cond) {                                                           \
			{                                                                 \
				then;                                                         \
			}                                                                 \
			_tw_cf_log_at(lvl, err, loc);                                     \
			goto label;                                                       \
		}                                                                     \
	})

#define tw_cf_goto_with_null_if_then_log_why(label, cond, then, lvl, err, fmt, ...) \
	tw_expr({                                                                       \
		if (cond) {                                                                 \
			{                                                                       \
				then;                                                               \
			}                                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);           \
			goto label;                                                             \
		}                                                                           \
	})

#define tw_cf_goto_with_null_if_then_log_at_why(label, cond, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                               \
		if (cond) {                                                                         \
			{                                                                               \
				then;                                                                       \
			}                                                                               \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                           \
			goto label;                                                                     \
		}                                                                                   \
	})

#define tw_cf_goto_with_null_if_null(label, ptr) \
	tw_expr({                                    \
		if (tw_unlikely((ptr) == NULL)) {        \
			goto label;                          \
		}                                        \
	})

#define tw_cf_goto_with_null_if_null_log(label, ptr, lvl, err) \
	tw_expr({                                                  \
		if (tw_unlikely((ptr) == NULL)) {                      \
			_tw_cf_log_at(lvl, err, tw_location);              \
			goto label;                                        \
		}                                                      \
	})

#define tw_cf_goto_with_null_if_null_log_at(label, ptr, lvl, err, loc) \
	tw_expr({                                                          \
		if (tw_unlikely((ptr) == NULL)) {                              \
			_tw_cf_log_at(lvl, err, loc);                              \
			goto label;                                                \
		}                                                              \
	})

#define tw_cf_goto_with_null_if_null_log_why(label, ptr, lvl, err, fmt, ...) \
	tw_expr({                                                                \
		if (tw_unlikely((ptr) == NULL)) {                                    \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);    \
			goto label;                                                      \
		}                                                                    \
	})

#define tw_cf_goto_with_null_if_null_log_at_why(label, ptr, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                        \
		if (tw_unlikely((ptr) == NULL)) {                                            \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                    \
			goto label;                                                              \
		}                                                                            \
	})

#define tw_cf_goto_with_null_if_null_then(label, ptr, then) \
	tw_expr({                                               \
		if (tw_unlikely((ptr) == NULL)) {                   \
			{                                               \
				then;                                       \
			}                                               \
			goto label;                                     \
		}                                                   \
	})

#define tw_cf_goto_with_null_if_null_then_log(label, ptr, then, lvl, err) \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at(lvl, err, tw_location);                         \
			goto label;                                                   \
		}                                                                 \
	})

#define tw_cf_goto_with_null_if_null_then_log_at(label, ptr, then, lvl, err, loc) \
	tw_expr({                                                                     \
		if (tw_unlikely((ptr) == NULL)) {                                         \
			{                                                                     \
				then;                                                             \
			}                                                                     \
			_tw_cf_log_at(lvl, err, loc);                                         \
			goto label;                                                           \
		}                                                                         \
	})

#define tw_cf_goto_with_null_if_null_then_log_why(label, ptr, then, lvl, err, fmt, ...) \
	tw_expr({                                                                           \
		if (tw_unlikely((ptr) == NULL)) {                                               \
			{                                                                           \
				then;                                                                   \
			}                                                                           \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);               \
			goto label;                                                                 \
		}                                                                               \
	})

#define tw_cf_goto_with_null_if_null_then_log_at_why(label, ptr, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                                   \
		if (tw_unlikely((ptr) == NULL)) {                                                       \
			{                                                                                   \
				then;                                                                           \
			}                                                                                   \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                               \
			goto label;                                                                         \
		}                                                                                       \
	})

#define tw_cf_goto_with_null_if_err(label, err) \
	tw_expr({                                   \
		if (tw_unlikely((err) != tw_ok)) {      \
			goto label;                         \
		}                                       \
	})

#define tw_cf_goto_with_null_if_err_log(label, err, lvl) \
	tw_expr({                                            \
		if (tw_unlikely((err) != tw_ok)) {               \
			_tw_cf_log_at(lvl, err, tw_location);        \
			goto label;                                  \
		}                                                \
	})

#define tw_cf_goto_with_null_if_err_log_at(label, err, lvl, loc) \
	tw_expr({                                                    \
		if (tw_unlikely((err) != tw_ok)) {                       \
			_tw_cf_log_at(lvl, err, loc);                        \
			goto label;                                          \
		}                                                        \
	})

#define tw_cf_goto_with_null_if_err_log_why(label, err, lvl, fmt, ...)    \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			goto label;                                                   \
		}                                                                 \
	})

#define tw_cf_goto_with_null_if_err_log_at_why(label, err, lvl, loc, fmt, ...) \
	tw_expr({                                                                  \
		if (tw_unlikely((err) != tw_ok)) {                                     \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);              \
			goto label;                                                        \
		}                                                                      \
	})

#define tw_cf_goto_with_null_if_err_then(label, err, then) \
	tw_expr({                                              \
		if (tw_unlikely((err) != tw_ok)) {                 \
			{                                              \
				then;                                      \
			}                                              \
			goto label;                                    \
		}                                                  \
	})

#define tw_cf_goto_with_null_if_err_then_log(label, err, then, lvl) \
	tw_expr({                                                       \
		if (tw_unlikely((err) != tw_ok)) {                          \
			{                                                       \
				then;                                               \
			}                                                       \
			_tw_cf_log_at(lvl, err, tw_location);                   \
			goto label;                                             \
		}                                                           \
	})

#define tw_cf_goto_with_null_if_err_then_log_at(label, err, then, lvl, loc) \
	tw_expr({                                                               \
		if (tw_unlikely((err) != tw_ok)) {                                  \
			{                                                               \
				then;                                                       \
			}                                                               \
			_tw_cf_log_at(lvl, err, loc);                                   \
			goto label;                                                     \
		}                                                                   \
	})

#define tw_cf_goto_with_null_if_err_then_log_why(label, err, then, lvl, fmt, ...) \
	tw_expr({                                                                     \
		if (tw_unlikely((err) != tw_ok)) {                                        \
			{                                                                     \
				then;                                                             \
			}                                                                     \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);         \
			goto label;                                                           \
		}                                                                         \
	})

#define tw_cf_goto_with_null_if_err_then_log_at_why(label, err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                                \
			{                                                                             \
				then;                                                                     \
			}                                                                             \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                         \
			goto label;                                                                   \
		}                                                                                 \
	})

#define tw_cf_return() tw_expr({ return; })

#define tw_cf_return_log(lvl, err)            \
	tw_expr({                                 \
		_tw_cf_log_at(lvl, err, tw_location); \
		return;                               \
	})

#define tw_cf_return_log_at(lvl, err, loc) \
	tw_expr({                              \
		_tw_cf_log_at(lvl, err, loc);      \
		return;                            \
	})

#define tw_cf_return_log_why(lvl, err, fmt, ...)                      \
	tw_expr({                                                         \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		return;                                                       \
	})

#define tw_cf_return_log_at_why(lvl, err, loc, fmt, ...)      \
	tw_expr({                                                 \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__); \
		return;                                               \
	})

#define tw_cf_return_if(cond) \
	tw_expr({                 \
		if (cond) {           \
			return;           \
		}                     \
	})

#define tw_cf_return_if_log(cond, lvl, err)       \
	tw_expr({                                     \
		if (cond) {                               \
			_tw_cf_log_at(lvl, err, tw_location); \
			return;                               \
		}                                         \
	})

#define tw_cf_return_if_log_at(cond, lvl, err, loc) \
	tw_expr({                                       \
		if (cond) {                                 \
			_tw_cf_log_at(lvl, err, loc);           \
			return;                                 \
		}                                           \
	})

#define tw_cf_return_if_log_why(cond, lvl, err, fmt, ...)                 \
	tw_expr({                                                             \
		if (cond) {                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return;                                                       \
		}                                                                 \
	})

#define tw_cf_return_if_log_at_why(cond, lvl, err, loc, fmt, ...) \
	tw_expr({                                                     \
		if (cond) {                                               \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__); \
			return;                                               \
		}                                                         \
	})

#define tw_cf_return_if_then(cond, then) \
	tw_expr({                            \
		if (cond) {                      \
			{                            \
				then;                    \
			}                            \
			return;                      \
		}                                \
	})

#define tw_cf_return_if_then_log(cond, then, lvl, err) \
	tw_expr({                                          \
		if (cond) {                                    \
			{                                          \
				then;                                  \
			}                                          \
			_tw_cf_log_at(lvl, err, tw_location);      \
			return;                                    \
		}                                              \
	})

#define tw_cf_return_if_then_log_at(cond, then, lvl, err, loc) \
	tw_expr({                                                  \
		if (cond) {                                            \
			{                                                  \
				then;                                          \
			}                                                  \
			_tw_cf_log_at(lvl, err, loc);                      \
			return;                                            \
		}                                                      \
	})

#define tw_cf_return_if_then_log_why(cond, then, lvl, err, fmt, ...)      \
	tw_expr({                                                             \
		if (cond) {                                                       \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return;                                                       \
		}                                                                 \
	})

#define tw_cf_return_if_then_log_at_why(cond, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                \
		if (cond) {                                                          \
			{                                                                \
				then;                                                        \
			}                                                                \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);            \
			return;                                                          \
		}                                                                    \
	})

#define tw_cf_return_if_null(ptr)         \
	tw_expr({                             \
		if (tw_unlikely((ptr) == NULL)) { \
			return;                       \
		}                                 \
	})

#define tw_cf_return_if_null_log(ptr, lvl, err)   \
	tw_expr({                                     \
		if (tw_unlikely((ptr) == NULL)) {         \
			_tw_cf_log_at(lvl, err, tw_location); \
			return;                               \
		}                                         \
	})

#define tw_cf_return_if_null_log_at(ptr, lvl, err, loc) \
	tw_expr({                                           \
		if (tw_unlikely((ptr) == NULL)) {               \
			_tw_cf_log_at(lvl, err, loc);               \
			return;                                     \
		}                                               \
	})

#define tw_cf_return_if_null_log_why(ptr, lvl, err, fmt, ...)             \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return;                                                       \
		}                                                                 \
	})

#define tw_cf_return_if_null_log_at_why(ptr, lvl, err, loc, fmt, ...) \
	tw_expr({                                                         \
		if (tw_unlikely((ptr) == NULL)) {                             \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);     \
			return;                                                   \
		}                                                             \
	})

#define tw_cf_return_if_null_then(ptr, then) \
	tw_expr({                                \
		if (tw_unlikely((ptr) == NULL)) {    \
			{                                \
				then;                        \
			}                                \
			return;                          \
		}                                    \
	})

#define tw_cf_return_if_null_then_log(ptr, then, lvl, err) \
	tw_expr({                                              \
		if (tw_unlikely((ptr) == NULL)) {                  \
			{                                              \
				then;                                      \
			}                                              \
			_tw_cf_log_at(lvl, err, tw_location);          \
			return;                                        \
		}                                                  \
	})

#define tw_cf_return_if_null_then_log_at(ptr, then, lvl, err, loc) \
	tw_expr({                                                      \
		if (tw_unlikely((ptr) == NULL)) {                          \
			{                                                      \
				then;                                              \
			}                                                      \
			_tw_cf_log_at(lvl, err, loc);                          \
			return;                                                \
		}                                                          \
	})

#define tw_cf_return_if_null_then_log_why(ptr, then, lvl, err, fmt, ...)  \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return;                                                       \
		}                                                                 \
	})

#define tw_cf_return_if_null_then_log_at_why(ptr, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                    \
		if (tw_unlikely((ptr) == NULL)) {                                        \
			{                                                                    \
				then;                                                            \
			}                                                                    \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                \
			return;                                                              \
		}                                                                        \
	})

#define tw_cf_return_if_err(err)           \
	tw_expr({                              \
		if (tw_unlikely((err) != tw_ok)) { \
			return;                        \
		}                                  \
	})

#define tw_cf_return_if_err_log(err, lvl)         \
	tw_expr({                                     \
		if (tw_unlikely((err) != tw_ok)) {        \
			_tw_cf_log_at(lvl, err, tw_location); \
			return;                               \
		}                                         \
	})

#define tw_cf_return_if_err_log_at(err, lvl, loc) \
	tw_expr({                                     \
		if (tw_unlikely((err) != tw_ok)) {        \
			_tw_cf_log_at(lvl, err, loc);         \
			return;                               \
		}                                         \
	})

#define tw_cf_return_if_err_log_why(err, lvl, fmt, ...)                   \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return;                                                       \
		}                                                                 \
	})

#define tw_cf_return_if_err_log_at_why(err, lvl, loc, fmt, ...)   \
	tw_expr({                                                     \
		if (tw_unlikely((err) != tw_ok)) {                        \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__); \
			return;                                               \
		}                                                         \
	})

#define tw_cf_return_if_err_then(err, then) \
	tw_expr({                               \
		if (tw_unlikely((err) != tw_ok)) {  \
			{                               \
				then;                       \
			}                               \
			return;                         \
		}                                   \
	})

#define tw_cf_return_if_err_then_log(err, then, lvl) \
	tw_expr({                                        \
		if (tw_unlikely((err) != tw_ok)) {           \
			{                                        \
				then;                                \
			}                                        \
			_tw_cf_log_at(lvl, err, tw_location);    \
			return;                                  \
		}                                            \
	})

#define tw_cf_return_if_err_then_log_at(err, then, lvl, loc) \
	tw_expr({                                                \
		if (tw_unlikely((err) != tw_ok)) {                   \
			{                                                \
				then;                                        \
			}                                                \
			_tw_cf_log_at(lvl, err, loc);                    \
			return;                                          \
		}                                                    \
	})

#define tw_cf_return_if_err_then_log_why(err, then, lvl, fmt, ...)        \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			{                                                             \
				then;                                                     \
			}                                                             \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return;                                                       \
		}                                                                 \
	})

#define tw_cf_return_if_err_then_log_at_why(err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                              \
		if (tw_unlikely((err) != tw_ok)) {                                 \
			{                                                              \
				then;                                                      \
			}                                                              \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);          \
			return;                                                        \
		}                                                                  \
	})

#define tw_cf_return_with(val) tw_expr({ return val; })

#define tw_cf_return_with_log(val, lvl, err)  \
	tw_expr({                                 \
		_tw_cf_log_at(lvl, err, tw_location); \
		return val;                           \
	})

#define tw_cf_return_with_log_at(val, lvl, err, loc) \
	tw_expr({                                        \
		_tw_cf_log_at(lvl, err, loc);                \
		return val;                                  \
	})

#define tw_cf_return_with_log_why(val, lvl, err, fmt, ...)            \
	tw_expr({                                                         \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		return val;                                                   \
	})

#define tw_cf_return_with_log_at_why(val, lvl, err, loc, fmt, ...) \
	tw_expr({                                                      \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);      \
		return val;                                                \
	})

#define tw_cf_return_with_if(val, cond) \
	tw_expr({                           \
		if (cond) {                     \
			return val;                 \
		}                               \
	})

#define tw_cf_return_with_if_log(val, cond, lvl, err) \
	tw_expr({                                         \
		if (cond) {                                   \
			_tw_cf_log_at(lvl, err, tw_location);     \
			return val;                               \
		}                                             \
	})

#define tw_cf_return_with_if_log_at(val, cond, lvl, err, loc) \
	tw_expr({                                                 \
		if (cond) {                                           \
			_tw_cf_log_at(lvl, err, loc);                     \
			return val;                                       \
		}                                                     \
	})

#define tw_cf_return_with_if_log_why(val, cond, lvl, err, fmt, ...)       \
	tw_expr({                                                             \
		if (cond) {                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return val;                                                   \
		}                                                                 \
	})

#define tw_cf_return_with_if_log_at_why(val, cond, lvl, err, loc, fmt, ...) \
	tw_expr({                                                               \
		if (cond) {                                                         \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);           \
			return val;                                                     \
		}                                                                   \
	})

#define tw_cf_return_with_if_then(val, cond, then) \
	tw_expr({                                      \
		if (cond) {                                \
			{                                      \
				then;                              \
			}                                      \
			return val;                            \
		}                                          \
	})

#define tw_cf_return_with_if_then_log(val, cond, then, lvl, err) \
	tw_expr({                                                    \
		if (cond) {                                              \
			{                                                    \
				then;                                            \
			}                                                    \
			_tw_cf_log_at(lvl, err, tw_location);                \
			return val;                                          \
		}                                                        \
	})

#define tw_cf_return_with_if_then_log_at(val, cond, then, lvl, err, loc) \
	tw_expr({                                                            \
		if (cond) {                                                      \
			{                                                            \
				then;                                                    \
			}                                                            \
			_tw_cf_log_at(lvl, err, loc);                                \
			return val;                                                  \
		}                                                                \
	})

#define tw_cf_return_with_if_then_log_why(val, cond, then, lvl, err, fmt, ...) \
	tw_expr({                                                                  \
		if (cond) {                                                            \
			{                                                                  \
				then;                                                          \
			}                                                                  \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);      \
			return val;                                                        \
		}                                                                      \
	})

#define tw_cf_return_with_if_then_log_at_why(val, cond, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                          \
		if (cond) {                                                                    \
			{                                                                          \
				then;                                                                  \
			}                                                                          \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                      \
			return val;                                                                \
		}                                                                              \
	})

#define tw_cf_return_with_if_null(val, ptr) \
	tw_expr({                               \
		if (tw_unlikely((ptr) == NULL)) {   \
			return val;                     \
		}                                   \
	})

#define tw_cf_return_with_if_null_log(val, ptr, lvl, err) \
	tw_expr({                                             \
		if (tw_unlikely((ptr) == NULL)) {                 \
			_tw_cf_log_at(lvl, err, tw_location);         \
			return val;                                   \
		}                                                 \
	})

#define tw_cf_return_with_if_null_log_at(val, ptr, lvl, err, loc) \
	tw_expr({                                                     \
		if (tw_unlikely((ptr) == NULL)) {                         \
			_tw_cf_log_at(lvl, err, loc);                         \
			return val;                                           \
		}                                                         \
	})

#define tw_cf_return_with_if_null_log_why(val, ptr, lvl, err, fmt, ...)   \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return val;                                                   \
		}                                                                 \
	})

#define tw_cf_return_with_if_null_log_at_why(val, ptr, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                   \
		if (tw_unlikely((ptr) == NULL)) {                                       \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);               \
			return val;                                                         \
		}                                                                       \
	})

#define tw_cf_return_with_if_null_then(val, ptr, then) \
	tw_expr({                                          \
		if (tw_unlikely((ptr) == NULL)) {              \
			{                                          \
				then;                                  \
			}                                          \
			return val;                                \
		}                                              \
	})

#define tw_cf_return_with_if_null_then_log(val, ptr, then, lvl, err) \
	tw_expr({                                                        \
		if (tw_unlikely((ptr) == NULL)) {                            \
			{                                                        \
				then;                                                \
			}                                                        \
			_tw_cf_log_at(lvl, err, tw_location);                    \
			return val;                                              \
		}                                                            \
	})

#define tw_cf_return_with_if_null_then_log_at(val, ptr, then, lvl, err, loc) \
	tw_expr({                                                                \
		if (tw_unlikely((ptr) == NULL)) {                                    \
			{                                                                \
				then;                                                        \
			}                                                                \
			_tw_cf_log_at(lvl, err, loc);                                    \
			return val;                                                      \
		}                                                                    \
	})

#define tw_cf_return_with_if_null_then_log_why(val, ptr, then, lvl, err, fmt, ...) \
	tw_expr({                                                                      \
		if (tw_unlikely((ptr) == NULL)) {                                          \
			{                                                                      \
				then;                                                              \
			}                                                                      \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);          \
			return val;                                                            \
		}                                                                          \
	})

#define tw_cf_return_with_if_null_then_log_at_why(val, ptr, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                              \
		if (tw_unlikely((ptr) == NULL)) {                                                  \
			{                                                                              \
				then;                                                                      \
			}                                                                              \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                          \
			return val;                                                                    \
		}                                                                                  \
	})

#define tw_cf_return_with_if_err(val, err) \
	tw_expr({                              \
		if (tw_unlikely((err) != tw_ok)) { \
			return val;                    \
		}                                  \
	})

#define tw_cf_return_with_if_err_log(val, err, lvl) \
	tw_expr({                                       \
		if (tw_unlikely((err) != tw_ok)) {          \
			_tw_cf_log_at(lvl, err, tw_location);   \
			return val;                             \
		}                                           \
	})

#define tw_cf_return_with_if_err_log_at(val, err, lvl, loc) \
	tw_expr({                                               \
		if (tw_unlikely((err) != tw_ok)) {                  \
			_tw_cf_log_at(lvl, err, loc);                   \
			return val;                                     \
		}                                                   \
	})

#define tw_cf_return_with_if_err_log_why(val, err, lvl, fmt, ...)         \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return val;                                                   \
		}                                                                 \
	})

#define tw_cf_return_with_if_err_log_at_why(val, err, lvl, loc, fmt, ...) \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);         \
			return val;                                                   \
		}                                                                 \
	})

#define tw_cf_return_with_if_err_then(val, err, then) \
	tw_expr({                                         \
		if (tw_unlikely((err) != tw_ok)) {            \
			{                                         \
				then;                                 \
			}                                         \
			return val;                               \
		}                                             \
	})

#define tw_cf_return_with_if_err_then_log(val, err, then, lvl) \
	tw_expr({                                                  \
		if (tw_unlikely((err) != tw_ok)) {                     \
			{                                                  \
				then;                                          \
			}                                                  \
			_tw_cf_log_at(lvl, err, tw_location);              \
			return val;                                        \
		}                                                      \
	})

#define tw_cf_return_with_if_err_then_log_at(val, err, then, lvl, loc) \
	tw_expr({                                                          \
		if (tw_unlikely((err) != tw_ok)) {                             \
			{                                                          \
				then;                                                  \
			}                                                          \
			_tw_cf_log_at(lvl, err, loc);                              \
			return val;                                                \
		}                                                              \
	})

#define tw_cf_return_with_if_err_then_log_why(val, err, then, lvl, fmt, ...) \
	tw_expr({                                                                \
		if (tw_unlikely((err) != tw_ok)) {                                   \
			{                                                                \
				then;                                                        \
			}                                                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);    \
			return val;                                                      \
		}                                                                    \
	})

#define tw_cf_return_with_if_err_then_log_at_why(val, err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                        \
		if (tw_unlikely((err) != tw_ok)) {                                           \
			{                                                                        \
				then;                                                                \
			}                                                                        \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                    \
			return val;                                                              \
		}                                                                            \
	})

#define tw_cf_return_with_err(err) tw_expr({ return err; })

#define tw_cf_return_with_err_log(err, lvl)   \
	tw_expr({                                 \
		_tw_cf_log_at(lvl, err, tw_location); \
		return err;                           \
	})

#define tw_cf_return_with_err_log_at(err, lvl, loc) \
	tw_expr({                                       \
		_tw_cf_log_at(lvl, err, loc);               \
		return err;                                 \
	})

#define tw_cf_return_with_err_log_why(err, lvl, fmt, ...)             \
	tw_expr({                                                         \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		return err;                                                   \
	})

#define tw_cf_return_with_err_log_at_why(err, lvl, loc, fmt, ...) \
	tw_expr({                                                     \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);     \
		return err;                                               \
	})

#define tw_cf_return_with_err_if(err, cond) \
	tw_expr({                               \
		if (cond) {                         \
			return err;                     \
		}                                   \
	})

#define tw_cf_return_with_err_if_log(err, cond, lvl) \
	tw_expr({                                        \
		if (cond) {                                  \
			_tw_cf_log_at(lvl, err, tw_location);    \
			return err;                              \
		}                                            \
	})

#define tw_cf_return_with_err_if_log_at(err, cond, lvl, loc) \
	tw_expr({                                                \
		if (cond) {                                          \
			_tw_cf_log_at(lvl, err, loc);                    \
			return err;                                      \
		}                                                    \
	})

#define tw_cf_return_with_err_if_log_why(err, cond, lvl, fmt, ...)        \
	tw_expr({                                                             \
		if (cond) {                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return err;                                                   \
		}                                                                 \
	})

#define tw_cf_return_with_err_if_log_at_why(err, cond, lvl, loc, fmt, ...) \
	tw_expr({                                                              \
		if (cond) {                                                        \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);          \
			return err;                                                    \
		}                                                                  \
	})

#define tw_cf_return_with_err_if_then(err, cond, then) \
	tw_expr({                                          \
		if (cond) {                                    \
			{                                          \
				then;                                  \
			}                                          \
			return err;                                \
		}                                              \
	})

#define tw_cf_return_with_err_if_then_log(err, cond, then, lvl) \
	tw_expr({                                                   \
		if (cond) {                                             \
			{                                                   \
				then;                                           \
			}                                                   \
			_tw_cf_log_at(lvl, err, tw_location);               \
			return err;                                         \
		}                                                       \
	})

#define tw_cf_return_with_err_if_then_log_at(err, cond, then, lvl, loc) \
	tw_expr({                                                           \
		if (cond) {                                                     \
			{                                                           \
				then;                                                   \
			}                                                           \
			_tw_cf_log_at(lvl, err, loc);                               \
			return err;                                                 \
		}                                                               \
	})

#define tw_cf_return_with_err_if_then_log_why(err, cond, then, lvl, fmt, ...) \
	tw_expr({                                                                 \
		if (cond) {                                                           \
			{                                                                 \
				then;                                                         \
			}                                                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);     \
			return err;                                                       \
		}                                                                     \
	})

#define tw_cf_return_with_err_if_then_log_at_why(err, cond, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                         \
		if (cond) {                                                                   \
			{                                                                         \
				then;                                                                 \
			}                                                                         \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                     \
			return err;                                                               \
		}                                                                             \
	})

#define tw_cf_return_with_err_if_null(err, ptr) \
	tw_expr({                                   \
		if (tw_unlikely((ptr) == NULL)) {       \
			return err;                         \
		}                                       \
	})

#define tw_cf_return_with_err_if_null_log(err, ptr, lvl) \
	tw_expr({                                            \
		if (tw_unlikely((ptr) == NULL)) {                \
			_tw_cf_log_at(lvl, err, tw_location);        \
			return err;                                  \
		}                                                \
	})

#define tw_cf_return_with_err_if_null_log_at(err, ptr, lvl, loc) \
	tw_expr({                                                    \
		if (tw_unlikely((ptr) == NULL)) {                        \
			_tw_cf_log_at(lvl, err, loc);                        \
			return err;                                          \
		}                                                        \
	})

#define tw_cf_return_with_err_if_null_log_why(err, ptr, lvl, fmt, ...)    \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return err;                                                   \
		}                                                                 \
	})

#define tw_cf_return_with_err_if_null_log_at_why(err, ptr, lvl, loc, fmt, ...) \
	tw_expr({                                                                  \
		if (tw_unlikely((ptr) == NULL)) {                                      \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);              \
			return err;                                                        \
		}                                                                      \
	})

#define tw_cf_return_with_err_if_null_then(err, ptr, then) \
	tw_expr({                                              \
		if (tw_unlikely((ptr) == NULL)) {                  \
			{                                              \
				then;                                      \
			}                                              \
			return err;                                    \
		}                                                  \
	})

#define tw_cf_return_with_err_if_null_then_log(err, ptr, then, lvl) \
	tw_expr({                                                       \
		if (tw_unlikely((ptr) == NULL)) {                           \
			{                                                       \
				then;                                               \
			}                                                       \
			_tw_cf_log_at(lvl, err, tw_location);                   \
			return err;                                             \
		}                                                           \
	})

#define tw_cf_return_with_err_if_null_then_log_at(err, ptr, then, lvl, loc) \
	tw_expr({                                                               \
		if (tw_unlikely((ptr) == NULL)) {                                   \
			{                                                               \
				then;                                                       \
			}                                                               \
			_tw_cf_log_at(lvl, err, loc);                                   \
			return err;                                                     \
		}                                                                   \
	})

#define tw_cf_return_with_err_if_null_then_log_why(err, ptr, then, lvl, fmt, ...) \
	tw_expr({                                                                     \
		if (tw_unlikely((ptr) == NULL)) {                                         \
			{                                                                     \
				then;                                                             \
			}                                                                     \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);         \
			return err;                                                           \
		}                                                                         \
	})

#define tw_cf_return_with_err_if_null_then_log_at_why(err, ptr, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                                 \
			{                                                                             \
				then;                                                                     \
			}                                                                             \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                         \
			return err;                                                                   \
		}                                                                                 \
	})

#define tw_cf_return_with_err_if_err(err)  \
	tw_expr({                              \
		if (tw_unlikely((err) != tw_ok)) { \
			return err;                    \
		}                                  \
	})

#define tw_cf_return_with_err_if_err_log(err, lvl) \
	tw_expr({                                      \
		if (tw_unlikely((err) != tw_ok)) {         \
			_tw_cf_log_at(lvl, err, tw_location);  \
			return err;                            \
		}                                          \
	})

#define tw_cf_return_with_err_if_err_log_at(err, lvl, loc) \
	tw_expr({                                              \
		if (tw_unlikely((err) != tw_ok)) {                 \
			_tw_cf_log_at(lvl, err, loc);                  \
			return err;                                    \
		}                                                  \
	})

#define tw_cf_return_with_err_if_err_log_why(err, lvl, fmt, ...)          \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return err;                                                   \
		}                                                                 \
	})

#define tw_cf_return_with_err_if_err_log_at_why(err, lvl, loc, fmt, ...) \
	tw_expr({                                                            \
		if (tw_unlikely((err) != tw_ok)) {                               \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);        \
			return err;                                                  \
		}                                                                \
	})

#define tw_cf_return_with_err_if_err_then(err, then) \
	tw_expr({                                        \
		if (tw_unlikely((err) != tw_ok)) {           \
			{                                        \
				then;                                \
			}                                        \
			return err;                              \
		}                                            \
	})

#define tw_cf_return_with_err_if_err_then_log(err, then, lvl) \
	tw_expr({                                                 \
		if (tw_unlikely((err) != tw_ok)) {                    \
			{                                                 \
				then;                                         \
			}                                                 \
			_tw_cf_log_at(lvl, err, tw_location);             \
			return err;                                       \
		}                                                     \
	})

#define tw_cf_return_with_err_if_err_then_log_at(err, then, lvl, loc) \
	tw_expr({                                                         \
		if (tw_unlikely((err) != tw_ok)) {                            \
			{                                                         \
				then;                                                 \
			}                                                         \
			_tw_cf_log_at(lvl, err, loc);                             \
			return err;                                               \
		}                                                             \
	})

#define tw_cf_return_with_err_if_err_then_log_why(err, then, lvl, fmt, ...) \
	tw_expr({                                                               \
		if (tw_unlikely((err) != tw_ok)) {                                  \
			{                                                               \
				then;                                                       \
			}                                                               \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);   \
			return err;                                                     \
		}                                                                   \
	})

#define tw_cf_return_with_err_if_err_then_log_at_why(err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                       \
		if (tw_unlikely((err) != tw_ok)) {                                          \
			{                                                                       \
				then;                                                               \
			}                                                                       \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                   \
			return err;                                                             \
		}                                                                           \
	})

#define tw_cf_return_with_null() tw_expr({ return NULL; })

#define tw_cf_return_with_null_log(lvl, err)  \
	tw_expr({                                 \
		_tw_cf_log_at(lvl, err, tw_location); \
		return NULL;                          \
	})

#define tw_cf_return_with_null_log_at(lvl, err, loc) \
	tw_expr({                                        \
		_tw_cf_log_at(lvl, err, loc);                \
		return NULL;                                 \
	})

#define tw_cf_return_with_null_log_why(lvl, err, fmt, ...)            \
	tw_expr({                                                         \
		_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
		return NULL;                                                  \
	})

#define tw_cf_return_with_null_log_at_why(lvl, err, loc, fmt, ...) \
	tw_expr({                                                      \
		_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);      \
		return NULL;                                               \
	})

#define tw_cf_return_with_null_if(cond) \
	tw_expr({                           \
		if (cond) {                     \
			return NULL;                \
		}                               \
	})

#define tw_cf_return_with_null_if_log(cond, lvl, err) \
	tw_expr({                                         \
		if (cond) {                                   \
			_tw_cf_log_at(lvl, err, tw_location);     \
			return NULL;                              \
		}                                             \
	})

#define tw_cf_return_with_null_if_log_at(cond, lvl, err, loc) \
	tw_expr({                                                 \
		if (cond) {                                           \
			_tw_cf_log_at(lvl, err, loc);                     \
			return NULL;                                      \
		}                                                     \
	})

#define tw_cf_return_with_null_if_log_why(cond, lvl, err, fmt, ...)       \
	tw_expr({                                                             \
		if (cond) {                                                       \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return NULL;                                                  \
		}                                                                 \
	})

#define tw_cf_return_with_null_if_log_at_why(cond, lvl, err, loc, fmt, ...) \
	tw_expr({                                                               \
		if (cond) {                                                         \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);           \
			return NULL;                                                    \
		}                                                                   \
	})

#define tw_cf_return_with_null_if_then(cond, then) \
	tw_expr({                                      \
		if (cond) {                                \
			{                                      \
				then;                              \
			}                                      \
			return NULL;                           \
		}                                          \
	})

#define tw_cf_return_with_null_if_then_log(cond, then, lvl, err) \
	tw_expr({                                                    \
		if (cond) {                                              \
			{                                                    \
				then;                                            \
			}                                                    \
			_tw_cf_log_at(lvl, err, tw_location);                \
			return NULL;                                         \
		}                                                        \
	})

#define tw_cf_return_with_null_if_then_log_at(cond, then, lvl, err, loc) \
	tw_expr({                                                            \
		if (cond) {                                                      \
			{                                                            \
				then;                                                    \
			}                                                            \
			_tw_cf_log_at(lvl, err, loc);                                \
			return NULL;                                                 \
		}                                                                \
	})

#define tw_cf_return_with_null_if_then_log_why(cond, then, lvl, err, fmt, ...) \
	tw_expr({                                                                  \
		if (cond) {                                                            \
			{                                                                  \
				then;                                                          \
			}                                                                  \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);      \
			return NULL;                                                       \
		}                                                                      \
	})

#define tw_cf_return_with_null_if_then_log_at_why(cond, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                          \
		if (cond) {                                                                    \
			{                                                                          \
				then;                                                                  \
			}                                                                          \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                      \
			return NULL;                                                               \
		}                                                                              \
	})

#define tw_cf_return_with_null_if_null(ptr) \
	tw_expr({                               \
		if (tw_unlikely((ptr) == NULL)) {   \
			return NULL;                    \
		}                                   \
	})

#define tw_cf_return_with_null_if_null_log(ptr, lvl, err) \
	tw_expr({                                             \
		if (tw_unlikely((ptr) == NULL)) {                 \
			_tw_cf_log_at(lvl, err, tw_location);         \
			return NULL;                                  \
		}                                                 \
	})

#define tw_cf_return_with_null_if_null_log_at(ptr, lvl, err, loc) \
	tw_expr({                                                     \
		if (tw_unlikely((ptr) == NULL)) {                         \
			_tw_cf_log_at(lvl, err, loc);                         \
			return NULL;                                          \
		}                                                         \
	})

#define tw_cf_return_with_null_if_null_log_why(ptr, lvl, err, fmt, ...)   \
	tw_expr({                                                             \
		if (tw_unlikely((ptr) == NULL)) {                                 \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return NULL;                                                  \
		}                                                                 \
	})

#define tw_cf_return_with_null_if_null_log_at_why(ptr, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                   \
		if (tw_unlikely((ptr) == NULL)) {                                       \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);               \
			return NULL;                                                        \
		}                                                                       \
	})

#define tw_cf_return_with_null_if_null_then(ptr, then) \
	tw_expr({                                          \
		if (tw_unlikely((ptr) == NULL)) {              \
			{                                          \
				then;                                  \
			}                                          \
			return NULL;                               \
		}                                              \
	})

#define tw_cf_return_with_null_if_null_then_log(ptr, then, lvl, err) \
	tw_expr({                                                        \
		if (tw_unlikely((ptr) == NULL)) {                            \
			{                                                        \
				then;                                                \
			}                                                        \
			_tw_cf_log_at(lvl, err, tw_location);                    \
			return NULL;                                             \
		}                                                            \
	})

#define tw_cf_return_with_null_if_null_then_log_at(ptr, then, lvl, err, loc) \
	tw_expr({                                                                \
		if (tw_unlikely((ptr) == NULL)) {                                    \
			{                                                                \
				then;                                                        \
			}                                                                \
			_tw_cf_log_at(lvl, err, loc);                                    \
			return NULL;                                                     \
		}                                                                    \
	})

#define tw_cf_return_with_null_if_null_then_log_why(ptr, then, lvl, err, fmt, ...) \
	tw_expr({                                                                      \
		if (tw_unlikely((ptr) == NULL)) {                                          \
			{                                                                      \
				then;                                                              \
			}                                                                      \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);          \
			return NULL;                                                           \
		}                                                                          \
	})

#define tw_cf_return_with_null_if_null_then_log_at_why(ptr, then, lvl, err, loc, fmt, ...) \
	tw_expr({                                                                              \
		if (tw_unlikely((ptr) == NULL)) {                                                  \
			{                                                                              \
				then;                                                                      \
			}                                                                              \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                          \
			return NULL;                                                                   \
		}                                                                                  \
	})

#define tw_cf_return_with_null_if_err(err) \
	tw_expr({                              \
		if (tw_unlikely((err) != tw_ok)) { \
			return NULL;                   \
		}                                  \
	})

#define tw_cf_return_with_null_if_err_log(err, lvl) \
	tw_expr({                                       \
		if (tw_unlikely((err) != tw_ok)) {          \
			_tw_cf_log_at(lvl, err, tw_location);   \
			return NULL;                            \
		}                                           \
	})

#define tw_cf_return_with_null_if_err_log_at(err, lvl, loc) \
	tw_expr({                                               \
		if (tw_unlikely((err) != tw_ok)) {                  \
			_tw_cf_log_at(lvl, err, loc);                   \
			return NULL;                                    \
		}                                                   \
	})

#define tw_cf_return_with_null_if_err_log_why(err, lvl, fmt, ...)         \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__); \
			return NULL;                                                  \
		}                                                                 \
	})

#define tw_cf_return_with_null_if_err_log_at_why(err, lvl, loc, fmt, ...) \
	tw_expr({                                                             \
		if (tw_unlikely((err) != tw_ok)) {                                \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);         \
			return NULL;                                                  \
		}                                                                 \
	})

#define tw_cf_return_with_null_if_err_then(err, then) \
	tw_expr({                                         \
		if (tw_unlikely((err) != tw_ok)) {            \
			{                                         \
				then;                                 \
			}                                         \
			return NULL;                              \
		}                                             \
	})

#define tw_cf_return_with_null_if_err_then_log(err, then, lvl) \
	tw_expr({                                                  \
		if (tw_unlikely((err) != tw_ok)) {                     \
			{                                                  \
				then;                                          \
			}                                                  \
			_tw_cf_log_at(lvl, err, tw_location);              \
			return NULL;                                       \
		}                                                      \
	})

#define tw_cf_return_with_null_if_err_then_log_at(err, then, lvl, loc) \
	tw_expr({                                                          \
		if (tw_unlikely((err) != tw_ok)) {                             \
			{                                                          \
				then;                                                  \
			}                                                          \
			_tw_cf_log_at(lvl, err, loc);                              \
			return NULL;                                               \
		}                                                              \
	})

#define tw_cf_return_with_null_if_err_then_log_why(err, then, lvl, fmt, ...) \
	tw_expr({                                                                \
		if (tw_unlikely((err) != tw_ok)) {                                   \
			{                                                                \
				then;                                                        \
			}                                                                \
			_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);    \
			return NULL;                                                     \
		}                                                                    \
	})

#define tw_cf_return_with_null_if_err_then_log_at_why(err, then, lvl, loc, fmt, ...) \
	tw_expr({                                                                        \
		if (tw_unlikely((err) != tw_ok)) {                                           \
			{                                                                        \
				then;                                                                \
			}                                                                        \
			_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);                    \
			return NULL;                                                             \
		}                                                                            \
	})
