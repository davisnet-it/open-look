/*
 * Declares public XView interfaces, types, and attributes for text
 * obj.
 *
 * (c) Copyright 1989 Sun Microsystems, Inc.
 * Sun design patents pending in the U.S. and foreign countries.
 *
 * Adapted to the CMake build system by Tomaz Stih
 *
 */
typedef struct text_obj {
	struct text_ops  *ops;
	caddr_t		  data;
}  text_obj;

typedef struct text_ops {
	text_obj *(*create)();
	unsigned int	  (*commit)();
	text_obj *(*destroy)();
	unsigned int	  (*sizeof_entity)();
	unsigned int	  (*get_length)();
	unsigned int	  (*get_position)();
	unsigned int	  (*set_position)();
	unsigned int	  (*read)();
	unsigned int	  (*replace)();
	unsigned int	  (*edit)();
}  text_ops;

#define TXT_BKCHAR	0
#define TXT_BKWORD	1
#define TXT_BKLINE	2
#define TXT_FWDCHAR	3
#define TXT_FWDWORD	4
#define TXT_FWDLINE	5

#define TXT_EDITCHARS	6

#define txt_commit(txt_obj)

#define txt_destroy(txt_obj)					\
		(*(txt_obj)->ops->destroy)((txt_obj))

#define txt_sizeof_entity(txt_obj)				\
		(*(txt_obj)->ops->sizeof_entity)((txt_obj))

#define txt_get_length(txt_obj)					\
		(*(txt_obj)->ops->get_length)((txt_obj))

#define txt_get_position(txt_obj)				\
		(*(txt_obj)->ops->get_position)((txt_obj))

#define txt_set_position(txt_obj, pos)				\
		(*(txt_obj)->ops->set_position)((txt_obj), pos)

#define txt_read(txt_obj, length, result, buffer)		\
		(*(txt_obj)->ops->read)((txt_obj),		\
					length,			\
					result,			\
					buffer)

#define txt_replace(txt_obj, end, length, result, replacement)	\
		(*(txt_obj)->ops->replace)((txt_obj),		\
					   end,			\
					   length,		\
					   result,		\
					    replacement)

#define txt_edit(txt_obj, code)					\
		(*(txt_obj)->ops->edit)((txt_obj),code)
