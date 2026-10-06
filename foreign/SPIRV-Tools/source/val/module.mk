sp             := $(sp).x
dirstack_$(sp) := $(d)
d              := $(dir)


SUBDIRS:= \
	# empty line

DIRS:=$(addprefix $(d)/,$(SUBDIRS))

$(eval $(foreach directory, $(DIRS), $(call directory-module,$(directory)) ))


FILES:= \
	basic_block.cpp \
	construct.cpp \
	function.cpp \
	instruction.cpp \
	validate_adjacency.cpp \
	validate_annotation.cpp \
	validate_arithmetics.cpp \
	validate_atomics.cpp \
	validate_barriers.cpp \
	validate_bitwise.cpp \
	validate_builtins.cpp \
	validate_capability.cpp \
	validate_cfg.cpp \
	validate_composites.cpp \
	validate_constants.cpp \
	validate_conversion.cpp \
	validate.cpp \
	validate_debug.cpp \
	validate_decorations.cpp \
	validate_derivatives.cpp \
	validate_dot_product.cpp \
	validate_execution_limitations.cpp \
	validate_explicit_layout.cpp \
	validate_extensions.cpp \
	validate_function.cpp \
	validate_graph.cpp \
	validate_group.cpp \
	validate_id.cpp \
	validate_image.cpp \
	validate_instruction.cpp \
	validate_interfaces.cpp \
	validate_invalid_type.cpp \
	validate_layout.cpp \
	validate_literals.cpp \
	validate_logical_pointers.cpp \
	validate_logicals.cpp \
	validate_memory.cpp \
	validate_memory_semantics.cpp \
	validate_mesh_shading.cpp \
	validate_misc.cpp \
	validate_mode_setting.cpp \
	validate_non_uniform.cpp \
	validate_pipe.cpp \
	validate_primitives.cpp \
	validate_ray_query.cpp \
	validate_ray_tracing.cpp \
	validate_ray_tracing_reorder.cpp \
	validate_scopes.cpp \
	validate_small_type_uses.cpp \
	validate_tensor.cpp \
	validate_tensor_layout.cpp \
	validate_type.cpp \
	validation_state.cpp \
	# empty line


SRC_$(d):=$(addprefix $(d)/,$(FILES)) $(foreach directory, $(DIRS), $(SRC_$(directory)) )


d  := $(dirstack_$(sp))
sp := $(basename $(sp))
