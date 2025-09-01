#include <vecmath.h>
#include <fileio.h>
#include <log.h>
#include <random>

namespace pine {

struct Ray {
  vec3 operator()(float t) const { return o + t * d; }

  vec3 o;
  vec3 d;
};

struct PhaseFunctionSample {
  vec3 wo;
  float f;
  float pdf;
};
float eval_henyey_greenstein(float cos_theta, float g) {
  auto denom = 1 + sqr(g) + 2 * g * cos_theta;
  return (1 - sqr(g)) / (denom * psl::safe_sqrt(denom) * Pi * 4);
}
float sample_henyey_greenstein(float xi, float g) {
  if (std::abs(g) < 1e-3f)
    return 1 - 2 * xi;
  else
    return -1 / (2 * g) *
           (1 + sqr(g) - sqr((1 - sqr(g)) / (1 + g - 2 * g * xi)));
}
struct HgPhaseFunction {
  HgPhaseFunction(float g = 0.0f) : g(g) {}

  PhaseFunctionSample sample(vec3 wi, vec2 u) const {
    auto ps = PhaseFunctionSample();
    auto cos_theta = sample_henyey_greenstein(u[0], g);

    auto sin_theta = psl::safe_sqrt(1 - sqr(cos_theta));
    auto phi = 2 * Pi * u[1];
    auto m = coordinate_system(wi);
    ps.wo = m * spherical_to_cartesian(phi, sin_theta, cos_theta);
    ps.pdf = eval_henyey_greenstein(cos_theta, g);
    ps.f = ps.pdf;
    return ps;
  }
  float f(vec3 wi, vec3 wo) const {
    return eval_henyey_greenstein(dot(wi, wo), g);
  }
  float pdf(vec3 wi, vec3 wo) const { return f(wi, wo); }

 private:
  float g;
};

struct Medium {
  HgPhaseFunction pf;
  float sigma;
};

struct Sampler {
  std::uniform_real_distribution<float> distri{0.0f, 1.0f};
  std::mt19937_64 engine;

  float next() { return distri(engine); };
  vec2 next2() { return vec2(next(), next()); };
};

struct Result {
  int depth;
  float r;
};
Result integrate(const Medium& medium, Ray ray, Sampler& sampler) {
  auto depth = 0;
  auto r = 0.0f;

  while (depth < 10000) {
    auto t = -psl::log(1 - sampler.next()) / medium.sigma;
    // LOG(t);

    if (ray(t).y > 0) {
      auto t_exit = (0 - ray.o.y) / ray.d.y;
      auto p_exit = ray(t_exit);
      r = psl::sqrt(psl::sqr(p_exit.x) + psl::sqr(p_exit.z));
      break;
    }

    auto d = medium.pf.sample(-ray.d, sampler.next2()).wo;

    ray.o = ray(t);
    ray.d = d;
    depth++;
  }

  return {.depth = depth, .r = r};
}

}  // namespace pine

using namespace pine;
int main(int argc, char const* argv[]) {
  auto sampler = Sampler();
  auto medium = Medium{.pf = HgPhaseFunction(-0.5f), .sigma = 1};

  long sum = 0;
  int n = 10000;
  auto samples = psl::vector<float>();

  for (int i = 0; i < n; i++) {
    auto [depth, r] =
        integrate(medium, {.o = {0, 0, 0}, .d = {0, -1, 0}}, sampler);
    sum += depth;
    samples.push_back(r);
  }
  LOG("Average depth: ", sum / n);
  write_string_file("r_distri", psl::to_string(samples).pop_back().pop_front());
}
