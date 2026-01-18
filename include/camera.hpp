#pragma once
#include <Eigen/Dense>

class Camera {
public:
    Eigen::Vector2f position{0, 0};

    Camera() = default;
    ~Camera() = default;

    void set_orthographic(float width, float height) {
        proj_.setIdentity();
        proj_(0,0) =  2.0f / width;
        proj_(1,1) = -2.0f / height;
        proj_(0,3) = -1.0f;
        proj_(1,3) =  1.0f;
    }

    
    Eigen::Matrix4f projection_matrix() const { return proj_; }
    Eigen::Matrix4f view_matrix() {
        update_view();
        return view_;
    };

private:
    Eigen::Matrix4f proj_;
    Eigen::Matrix4f view_;

    void update_view() {
        view_.setIdentity();
        view_(0,3) = -position.x();
        view_(1,3) = -position.y();
    }
};