#ifndef JOINT_MATRIX_COMMANDS_H
#define JOINT_MATRIX_COMMANDS_H
/* Geometry commands used to apply a joint animation result. */
enum JointMatrixCommand {
    JOINT_MTX_MULT_4X3 = 0x19, JOINT_MTX_MULT_3X3 = 0x1a,
    JOINT_MTX_SCALE = 0x1b, JOINT_MTX_TRANSLATE = 0x1c
};
enum JointResultOffset {
    JOINT_RESULT_SCALE = 4, JOINT_RESULT_SCALE_EX0 = 0x10,
    JOINT_RESULT_ROTATION = 0x28, JOINT_RESULT_TRANSLATION = 0x4c
};
/* Node resource flags select an implicit unit scale. */
enum JointNodeScaleFlags { JOINT_NODE_SCALE_ONE = 4 };
#endif
