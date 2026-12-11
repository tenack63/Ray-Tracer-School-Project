#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "hittable.h"

class triangle : public hittable
{
    public:
        triangle(point3& origin, const vec3& u, const vec3& v, shared_ptr<material> mat): origin(origin), u(u), v(v), mat(mat) 
        {
            edge1 = u - origin;
            edge2 = v - origin;
            normal = cross(edge1, edge2);

            set_bounding_box();
        }

        void set_bounding_box()
        {
            auto bboxu = aabb(origin, u);
            auto bboxv = aabb(origin, v);
            bbox = aabb(bboxu, bboxv);
        }

        bool hit(const ray& r, interval ray_t, hit_record& rec) const override 
        {
            if (dot(normal, r.direction()) > 0) { return false; }

            vec3 ray_cross_edge2 = cross(r.direction(), edge2);
            auto det = dot(edge1, ray_cross_edge2);

            if (abs(det) < 1e-8) { return false; }
            det = 1 / det;

            vec3 s = r.origin() - origin;
            rec.u = det * dot(s, ray_cross_edge2);

            if (!ray_t.contains(rec.u)) { return false; }

            vec3 s_cross_e1 = cross(s, edge1);
            rec.v = det * dot(r.direction(), s_cross_e1);

            if (!ray_t.contains(rec.v)) { return false; }

            auto t = det * dot(edge2, s_cross_e1);

            if(!ray_t.contains(t)) { return false; }
            
            rec.t = t;
            rec.p = r.at(t);
            rec.mat = mat;
            rec.set_face_normal(r, normal);

            return true;
        }

        aabb bounding_box() const override { return bbox; }

    private:
        point3 origin;
        vec3 u, v;
        vec3 edge1, edge2;
        vec3 normal;
        aabb bbox;
        shared_ptr<material> mat;
};

#endif